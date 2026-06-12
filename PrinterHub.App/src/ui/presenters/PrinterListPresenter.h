#pragma once

#include "pch.h"
#include "ViewModel/PrinterVM.h"
#include "core/EventBus.h"
#include "core/PrinterHubContext.h"
#include <memory>

#include "ui/controllers/SortController.h"

class CListCtrl;

namespace PrinterHub::App
{
    class PrinterListPresenter
    {
    public:
        // Constructor with dependency injection
        PrinterListPresenter(
            CListCtrl& printerListCtrl,
            PrinterHub::Core::PrinterHubContext& context);

        ~PrinterListPresenter();

        void Initialize();
        void SortBy(int col) const;

        void HandleGetDispInfo(NMLVDISPINFO* pDispInfo);

        void RefreshPrinterList(int focusOnIndex = 0);

        void OnPrinterAdded(const PrinterChangedEvent& evt);

        void OnFilterApplied(const PrinterFilterAppliedEvent& evt);
        
        void OnManagerHasApplyChanged(const PrinterManagerHasApplyChanged& evt);
        void SetSelectedPrinterIndex(int index);
        void OpenUpdateFirmwareDialog();
        void OpenEditPrinterDialog() const;
        void OpenDeletePrinterDialog() const;
        void SetShowRetired(BOOL bool_) const;

    private:
        // UI control reference
        CListCtrl& m_printerListCtrl;

        // Context for accessing the printer manager
        PrinterHub::Core::PrinterHubContext& m_context;
        std::unique_ptr<SortController> m_sortController;
        
        int m_selectedPrinterIndex;

        int m_cacheRow = -1;
        PrinterVM m_cachePrinter;

        EventBus::Receiver m_receiver;

        std::wstring GetCellText(int row, int col) const;

        void UpdateCacheIfNeeded(int row);
    };
}

