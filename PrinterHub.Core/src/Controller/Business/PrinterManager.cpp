#include "PrinterManager.h"

#include "Controller/EventWrappers/DefinedEvent.h"
#include "worker/AsyncTask.h"
#include "core/CoreConfig.h"
#include "core/EventBus.h"
#include "io/PrinterParser.h"
#include "io/PrinterFormatter.h"

using namespace PrinterHub::Core;

PrinterManager::PrinterManager()
    : m_isFiltering(false),
      m_showRetired(false),
      m_sortAscending(true),
      m_sortStrategy(nullptr)
{
    std::cout << "PrinterManager created.\n";
    m_receiver.Listen<PrinterChangedEvent>(this, &PrinterManager::OnPrinterChanged);
    RefreshFilterCacheSync();
}

PrinterManager::PrinterManager(const PrinterManager& other)
    : m_printers(other.m_printers),
      m_sortStrategy(other.m_sortStrategy),
      m_isFiltering(other.m_isFiltering),
      m_showRetired(other.m_showRetired),
      m_sortAscending(other.m_sortAscending),
      m_activePredicate(other.m_activePredicate),
      m_printerFilterCaches(other.m_printerFilterCaches)
{
    m_receiver.Listen<PrinterChangedEvent>(this, &PrinterManager::OnPrinterChanged);
}

PrinterManager& PrinterManager::operator=(const PrinterManager& other)
{
    if (this == &other) return *this;
    std::scoped_lock lock(m_mutex, other.m_mutex);
    this->m_printers = other.m_printers;
    this->m_sortStrategy = other.m_sortStrategy;
    this->m_isFiltering = other.m_isFiltering;
    this->m_showRetired = other.m_showRetired;
    this->m_sortAscending = other.m_sortAscending;
    this->m_activePredicate = other.m_activePredicate;
    this->m_printerFilterCaches = other.m_printerFilterCaches;
    return *this;
}

bool PrinterManager::Add(const std::shared_ptr<Printer>& printerInfo)
{
    std::scoped_lock lock(m_mutex);
    if (printerInfo == nullptr)
    {
        return false;
    }
    m_printers.Add(printerInfo);
    RefreshFilterCacheSync();
    return true;
}

void PrinterManager::RemovePrinter(const std::string& printerId)
{
    std::scoped_lock lock(m_mutex);
    m_printers.Remove(printerId);
    RefreshFilterCacheSync();
}

void PrinterManager::SavePrinters(const std::string& path) const
{
    std::scoped_lock lock(m_mutex);
    std::string tmpPath = path;
    if (path.empty())    {
        tmpPath = CoreConfig::GetInstance().GetPrinterListPath();
    }
    m_printers.Save(tmpPath, std::make_shared<PrinterFormatter>());
}

std::vector<std::shared_ptr<Printer>> PrinterManager::GetAllPrinters() const
{
    return m_printers.GetAll();
}

size_t PrinterManager::GetPrinterCount() const
{
    std::scoped_lock lock(m_mutex);

    if (IsFiltering())
    {
        return m_printerFilterCaches.size();
    }
    return m_printers.Size();
}

bool PrinterManager::SoftDeletePrinter(const std::string& id)
{
    std::scoped_lock lock(m_mutex);
    auto printer = m_printers.FindById(id);
    if (printer == nullptr)
    {
        return false;
    }
    printer->SoftDelete();
    RefreshFilterCacheSync();
    return true;
}

void PrinterManager::ReplaceAll(std::vector<std::shared_ptr<Printer>>&& vector)
{
    std::scoped_lock lock(m_mutex);
    m_printers.ReplaceAll(std::move(vector));
    RefreshFilterCacheSync();
    EventBus::Get().Publish<PrinterManagerHasApplyChanged>();
}

const std::vector<std::shared_ptr<Printer>>& PrinterHub::Core::PrinterManager::GetCache() const
{
    std::scoped_lock lock(m_mutex);
    return m_printerFilterCaches;
}

void PrinterHub::Core::PrinterManager::CancelFiltering()
{
    {
        std::scoped_lock lock(m_mutex);
        m_activePredicate = nullptr;
        RefreshFilterCacheSync();
    }
    EventBus::Get().Publish<PrinterFilterAppliedEvent>({ m_printerFilterCaches.size() });
}

int PrinterManager::GetPrinterIndexBy(const std::function<bool(const std::shared_ptr<Printer>&)>& predicate) const
{
    return m_printers.IndexOf(predicate);
}


std::shared_ptr<Printer> PrinterManager::GetPrinterById(const std::string& id) const
{
    return m_printers.FindById(id);
}

std::shared_ptr<Printer> PrinterManager::GetAt(size_t index) const
{
    std::scoped_lock lock(m_mutex);

    if (IsFiltering())
    {
        if (index >= m_printerFilterCaches.size())
        {
            return nullptr;
        }
        return m_printerFilterCaches[index];
    }
    return m_printers.GetAt(index);
}

void PrinterManager::FilterPrinter(
    const std::function<bool(const std::shared_ptr<Printer>&)>& predicate,
    const std::function<void(int)>& onFinish
)
{
    AsyncTask::Run([this, predicate, onFinish]()
    {
        std::scoped_lock lock(m_mutex);
        m_activePredicate = predicate;
        RefreshFilterCacheSync();
        if (onFinish) onFinish(static_cast<int>(m_printerFilterCaches.size()));
        EventBus::Get().Publish<PrinterFilterAppliedEvent>({ m_printerFilterCaches.size()});
    });
}

void PrinterManager::RefreshFilterCacheSync()
{
    auto combinedPredicate = [this](const std::shared_ptr<Printer>& p) {
        if (!m_showRetired && p->GetStatus() == Status::RETIRED) {
            return false;
        }
        if (m_activePredicate && !m_activePredicate(p)) {
            return false;
        }
        return true;
    };

    auto filtered = m_printers.Filter(combinedPredicate);

    if (m_sortStrategy)
    {
        filtered = m_sortStrategy->Sort(filtered);
        if (!m_sortAscending)
        {
            std::ranges::reverse(filtered);
        }
    }

    m_printerFilterCaches = std::move(filtered);
    m_isFiltering = true;
}

void PrinterManager::SetShowRetired(bool show, const std::function<void(int)>& onFinish)
{
    AsyncTask::Run([this, show, onFinish]()
    {
        std::scoped_lock lock(m_mutex);
        m_showRetired = show;
        RefreshFilterCacheSync();
        if (onFinish) onFinish(static_cast<int>(m_printerFilterCaches.size()));
        EventBus::Get().Publish<PrinterFilterAppliedEvent>({ m_printerFilterCaches.size()});
    });
}

void PrinterManager::SetSortStrategy(ISortStrategy* strategy, bool ascending, const std::function<void(int)>& onFinish)
{
    AsyncTask::Run([this, strategy, ascending, onFinish]()
    {
        std::scoped_lock lock(m_mutex);
        m_sortStrategy = strategy;
        m_sortAscending = ascending;
        RefreshFilterCacheSync();
        if (onFinish) onFinish(static_cast<int>(m_printerFilterCaches.size()));
        EventBus::Get().Publish<PrinterFilterAppliedEvent>({ m_printerFilterCaches.size()});
    });
}

void PrinterManager::ClearSortStrategy(const std::function<void(int)>& onFinish)
{
    AsyncTask::Run([this, onFinish]()
    {
        std::scoped_lock lock(m_mutex);
        m_sortStrategy = nullptr;
        RefreshFilterCacheSync();
        if (onFinish) onFinish(static_cast<int>(m_printerFilterCaches.size()));
        EventBus::Get().Publish<PrinterFilterAppliedEvent>({ m_printerFilterCaches.size()});
    });
}

void PrinterManager::OnPrinterChanged(const PrinterChangedEvent& evt)
{
    if (evt.result)
    {
        std::scoped_lock lock(m_mutex);
        RefreshFilterCacheSync();
    }
}
