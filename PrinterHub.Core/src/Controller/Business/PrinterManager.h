#pragma once

#include "FirmwareQueue.h"
#include "core_pch.h"
#include "Controller/EventWrappers/DefinedEvent.h"
#include "core/EventBus.h"
#include "core/Repository.h"
#include "core/ISortStrategy.h"
#include "domain/Printer/Printer.h"
#include "core/Utils.h"

namespace PrinterHub::Core
{
    class PrinterManager
    {
    private:
        std::vector<std::shared_ptr<Printer>> m_printerFilterCaches; // Cache for quick access
        Repository<std::shared_ptr<Printer>> m_printers;
        mutable std::mutex m_mutex; // For thread safety
        ISortStrategy* m_sortStrategy;
        bool m_isFiltering;
        bool m_showRetired;
        bool m_sortAscending;
        std::function<bool(const std::shared_ptr<Printer>&)> m_activePredicate;
        EventBus::Receiver m_receiver;

        void RefreshFilterCacheSync();
        void OnPrinterChanged(const PrinterChangedEvent& evt);

    public:
        PrinterManager();
        PrinterManager(const PrinterManager& other);
        PrinterManager& operator=(const PrinterManager& other);

        bool Add(const std::shared_ptr<Printer>& printerInfo);
        void RemovePrinter(const std::string& printerId);
        void SavePrinters(const std::string& path = {}) const;
        std::vector<std::shared_ptr<Printer>> GetAllPrinters() const;
        [[nodiscard]] std::shared_ptr<Printer> GetPrinterById(const std::string& id) const;
        void FilterPrinter(
            const std::function<bool(const std::shared_ptr<Printer>&)>& predicate,
            const std::function<void(int)>& onFinish = nullptr
        );
        size_t GetPrinterCount() const;
        std::shared_ptr<Printer> GetAt(size_t index) const;
        bool SoftDeletePrinter(const std::string& id);

        void ReplaceAll(std::vector<std::shared_ptr<Printer>>&& vector);
        const std::vector<std::shared_ptr<Printer>>& GetCache() const;
        void CancelFiltering();
        bool IsFiltering() const { return m_isFiltering; }
        int GetPrinterIndexBy(const std::function<bool(const std::shared_ptr<Printer>&)>& predicate) const;

        void SetShowRetired(bool show, const std::function<void(int)>& onFinish = nullptr);
        void SetSortStrategy(ISortStrategy* strategy, bool ascending = true, const std::function<void(int)>& onFinish = nullptr);
        void ClearSortStrategy(const std::function<void(int)>& onFinish = nullptr);
        
        bool IsShowRetired() const { return m_showRetired; }
        bool IsSortAscending() const { return m_sortAscending; }
    };
}
