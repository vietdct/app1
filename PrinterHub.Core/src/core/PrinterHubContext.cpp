#include "PrinterHubContext.h"

#include "CoreConfig.h"
#include "Controller/EventWrappers/DefinedEvent.h"
#include "io/FirmwareLog.h"
#include "worker/LoadWorker.h"
#include "Controller/Business/FirmwareQueue.h"

void PrinterHub::Core::PrinterHubContext::OnPrinterInitialized(const std::function<void()>& callback)
{
    m_onPrinterInitializedCallback = callback;
}

void PrinterHub::Core::PrinterHubContext::ImportPrinter(const std::string& path) const
{
    AsyncTask::Run([this, path]()
    {
        LoadWorker worker;
        worker.LoadPrinters(path, m_printerManager);
    });
}

void PrinterHub::Core::PrinterHubContext::ImportFirmwareHistory(const std::string& path) const
{
    AsyncTask::Run([this, path]()
    {
        LoadWorker worker;
        worker.LoadFirmware(path, m_firmwareManager);
    });
}

void PrinterHub::Core::PrinterHubContext::ExportPrinter(const std::string& path) const
{
    AsyncTask::Run([this, path]()
    {
        m_printerManager->SavePrinters(path);
    });
}

void PrinterHub::Core::PrinterHubContext::ExportFirmwareHistory(const std::string& path) const
{
    AsyncTask::Run([this, path]()
    {
        firmware_manager()->SaveFirmware(path);
    });
}

bool PrinterHub::Core::PrinterHubContext::Empty()
{
    return m_brandManager.Size() == 0;
}

void PrinterHub::Core::PrinterHubContext::OnPrinterLoadSuccess(const PrinterLoadSuccessEvent& evt)
{
    m_onPrinterInitializedCallback();
}

PrinterHub::Core::PrinterHubContext::PrinterHubContext() :
    m_printerManager(std::make_shared<PrinterManager>()),
    m_firmwareManager(std::make_shared<FirmwareManager>()),
    m_firmwareQueue(new FirmwareQueue(m_printerManager, m_firmwareManager)),
    m_ticketService(std::make_shared<TicketService>())

{
    //m_receiver.Listen<PrinterLoadSuccessEvent>(this , &PrinterHubContext::OnPrinterLoadSuccess);
}

void PrinterHub::Core::PrinterHubContext::Initialize()
{
    m_brandManager.Load();
    //AsyncTask::Run([this]()
    //{
    //    LoadWorker worker(m_printerManager, m_firmwareManager);
    //    worker.DoWork([]()
    //    {
    //        EventBus::Get().Publish<PrinterLoadSuccessEvent>();
    //    });
    //});
}

PrinterHub::Core::PrinterHubContext::~PrinterHubContext()
{
    delete m_firmwareQueue;
}
