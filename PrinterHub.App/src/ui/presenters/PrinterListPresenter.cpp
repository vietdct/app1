#include "pch.h"
#include "PrinterListPresenter.h"
#include "afxcmn.h"
#include "FirmwareScreen.h"
#include "Controller/Commands/DeletePrinterCommand.h"
#include "ui/AddPrinterDialog.h"
#include "ui/UpdateFirmwareScreen.h"
#include "ViewModel/PrinterVM.h"

namespace PrinterHub::App
{
    PrinterListPresenter::PrinterListPresenter(
        CListCtrl& printerListCtrl,
        PrinterHub::Core::PrinterHubContext& context)
        : m_printerListCtrl(printerListCtrl),
          m_context(context),
          m_cacheRow(-1)
    {
        // Subscribe to printer events
        m_receiver.Listen<PrinterChangedEvent>(this, &PrinterListPresenter::OnPrinterAdded);
        m_receiver.Listen<PrinterFilterAppliedEvent>(this, &PrinterListPresenter::OnFilterApplied);
        m_receiver.Listen<PrinterManagerHasApplyChanged>(this, &PrinterListPresenter::OnManagerHasApplyChanged);
    }

    PrinterListPresenter::~PrinterListPresenter()
    {
    }

    void PrinterListPresenter::Initialize()
    {
        m_printerListCtrl.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_DOUBLEBUFFER);
        m_printerListCtrl.InsertColumn(0, _T("Model"), LVCFMT_LEFT, 150);
        m_printerListCtrl.InsertColumn(1, _T("Purchase date"), LVCFMT_LEFT, 300);
        m_printerListCtrl.InsertColumn(2, _T("Warranty"), LVCFMT_LEFT, 100);
        m_printerListCtrl.InsertColumn(3, _T("Brand"), LVCFMT_LEFT, 100);
        m_printerListCtrl.InsertColumn(4, _T("Status"), LVCFMT_LEFT, 100);
        m_printerListCtrl.SetItemCount(0);
        
        m_sortController = std::make_unique<SortController>(m_context);
        m_sortController->RegisterSortStrategy(0, new Core::SortByModelName());
        m_sortController->RegisterSortStrategy(1, new Core::SortByPurchaseDate());
        m_sortController->RegisterSortStrategy(2, new Core::SortByWarranty());
        m_sortController->RegisterSortStrategy(3, new Core::SortByBrandName());
        m_sortController->RegisterSortStrategy(4, new Core::SortByStatus());
    }
    
    void PrinterListPresenter::SortBy(int col) const
    {
        m_sortController->Sort(col);
    }

    void PrinterListPresenter::HandleGetDispInfo(NMLVDISPINFO* pDispInfo)
    {
        LVITEM* pItem = &(pDispInfo->item);

        if (!(pItem->mask & LVIF_TEXT))
        {
            return;
        }

        int row = pItem->iItem;
        int col = pItem->iSubItem;

        UpdateCacheIfNeeded(row);

        std::wstring text;
        switch (col)
        {
        case 0:
            text = m_cachePrinter.model;
            break;
        case 1:
            text = m_cachePrinter.purchaseDate;
            break;
        case 2:
            text = m_cachePrinter.warranty;
            break;
        case 3:
            text = m_cachePrinter.brand;
            break;
        case 4:
            text = m_cachePrinter.status;
            break;
        default:
            break;
        }

        // Copy to pItem->pszText with bounds checking
        if (!text.empty())
        {
            lstrcpyn(pItem->pszText, text.c_str(), pItem->cchTextMax);
        }
    }

    void PrinterListPresenter::RefreshPrinterList(int focusOnIndex)
    {
        int totalItemCount = static_cast<int>(m_context.printer_manager()->GetPrinterCount());
        m_printerListCtrl.SetItemCount(totalItemCount);
        m_printerListCtrl.SetItemState(-1, 0, LVIS_SELECTED); 
        m_printerListCtrl.SetItemState(focusOnIndex, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
        m_printerListCtrl.EnsureVisible(focusOnIndex, FALSE);
        m_printerListCtrl.SetFocus();
        m_cacheRow = -1; // Invalidate cache
    }

    void PrinterListPresenter::OnPrinterAdded(const PrinterChangedEvent& evt)
    {
        int index = static_cast<int>(m_context.printer_manager()->GetPrinterCount()) - 1;
        if (!evt.printerId.empty())
        {
            index = m_context.printer_manager()->GetPrinterIndexBy([&](const std::shared_ptr<Core::Printer>& printer)
            {
                return printer->GetId() == evt.printerId;
            });
        }
        RefreshPrinterList(index);
    }

    void PrinterListPresenter::OnFilterApplied(const PrinterFilterAppliedEvent& evt)
    {
        RefreshPrinterList();
    }

    void PrinterListPresenter::OnManagerHasApplyChanged(const PrinterManagerHasApplyChanged& evt)
    {
        RefreshPrinterList();
    }

    void PrinterListPresenter::SetSelectedPrinterIndex(int index)
    {
        m_selectedPrinterIndex = index;
    }

    void PrinterListPresenter::OpenUpdateFirmwareDialog()
    { 
		UpdateFirmwareScreen updateFirmwareScreen(m_context, m_selectedPrinterIndex);
        updateFirmwareScreen.DoModal();
    }

    void PrinterListPresenter::OpenEditPrinterDialog() const
    {
        auto printer = m_context.printer_manager()->GetAt(m_selectedPrinterIndex);
        AddPrinterDialog dlg(m_context, printer);
        auto result = dlg.DoModal();
        if (result == IDOK)
        {
            
        }
    }

    void PrinterListPresenter::OpenDeletePrinterDialog() const
    {
        auto result = AfxMessageBox(_T("Are you sure you want to delete this printer?"), MB_ICONWARNING | MB_YESNO);
        if (result == IDYES)
        {
            auto selectedPrinter = m_context.printer_manager()->GetAt(m_selectedPrinterIndex);
            auto deleteCmd = std::make_shared<Core::DeletePrinterCommand>(selectedPrinter->GetId(), m_context.printer_manager());
            m_context.undo_redo_manager().Execute(deleteCmd);
        }
    }

    void PrinterListPresenter::SetShowRetired(BOOL bool_) const
    {
        m_context.printer_manager()->SetShowRetired(bool_);
    }

    void PrinterListPresenter::UpdateCacheIfNeeded(int row)
    {
        if (m_cacheRow != row)
        {
            if (const auto& printer = m_context.printer_manager()->GetAt(row))
            {
                m_cachePrinter = PrinterVM(*printer);
                m_cacheRow = row;
            }
            else
            {
                m_cachePrinter = PrinterVM();
                m_cacheRow = row;
            }
        }
    }
}

