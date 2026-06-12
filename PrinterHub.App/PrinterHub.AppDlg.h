// PrinterHub.AppDlg.h : header file
//

#pragma once
#include "ViewModel/PrinterVM.h"
#include "core/EventBus.h"
#include "core/PrinterHubContext.h"
#include "Events/DefinedEvent.h"
#include "src/ui/controllers/SmartSearchController.h"
#include "src/ui/presenters/PrinterListPresenter.h"
#include "src/ui/components/LoadingIndicator.h"
#include <memory>

#include "ui/components/ToolBarController.h"
#include "ui/components/Menu/CMenuManager.h"
#include "ui/components/SwitchControl/CSwitchCtrl.h"
#include "ui/controllers/SortController.h"


// CPrinterHubAppDlg dialog
class CPrinterHubAppDlg : public CDialogEx
{
    // Construction
public:
    CPrinterHubAppDlg( CWnd* pParent = nullptr); // standard constructor

    // Dialog Data
#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_PRINTERHUBAPP_DIALOG };
#endif

protected:
    virtual void DoDataExchange(CDataExchange* pDX); // DDX/DDV support

    // Implementation
protected:
    HICON m_hIcon;

    void LoadData() const;
    // Generated message map functions
    virtual BOOL OnInitDialog();
    afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
    afx_msg void OnPaint();
    afx_msg HCURSOR OnQueryDragIcon();
    afx_msg void OnEnChangeTxtTest();
    afx_msg void OnBnClickedButtonClear();
    afx_msg void OnBnClickedButtonfw();
    afx_msg void OnTimer(UINT_PTR nIDEvent);
    afx_msg void OnGetdispinfoListPrinter(NMHDR* pNMHDR, LRESULT* pResult);
    void SortByColumn(int column);
    void OnColumnClick(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnRclickListPrinter(NMHDR* pNMHDR, LRESULT* pResult);

    afx_msg void OnBnClickedUpgradeFw();
    afx_msg void OnBnClickedEditPrinter();
    afx_msg void OnBnClickedDeletePrinter();

    DECLARE_MESSAGE_MAP()
    
    BOOL PreTranslateMessage(MSG* pMsg) override;

    afx_msg void OnBnClickedNew();
    afx_msg void OnBnClickedOpen();
    afx_msg void OnBnClickedSave();
    afx_msg void OnBnClickedUndo();
    afx_msg void OnBnClickedRedo();

    void OnMenuBarCommand(UINT commandId);
    void UpdateTitle(BOOL bIsDirty);
private
:
    // UI Controls
    CListCtrl m_printerListCtrl;
    CListBox m_listSuggestions;
    CEdit m_editSearch;
    CString m_editSearchTxt;
    CString m_strBaseTitle;
	PrinterHub::App::CSwitchCtrl m_switchCtrl;

    // Application Context
    std::shared_ptr<PrinterHub::Core::PrinterHubContext> m_context;

    // Event Bus
    EventBus::Receiver m_receiver;

    // UI Components (manage themselves)
    std::unique_ptr<PrinterHub::App::SmartSearchController> m_searchController;
    std::unique_ptr<PrinterHub::App::PrinterListPresenter> m_listPresenter;
    std::unique_ptr<PrinterHub::App::LoadingIndicator> m_loadingIndicator;
    std::unique_ptr<PrinterHub::App::ToolBarController> m_toolbarControl;
    std::unique_ptr<PrinterHub::App::CMenuManager> m_menuManager;


    // Event Handlers
    // void OnPrinterAdded(const OnPrinterAddedEvent& evt);
    void OnPrinterFilterApplied(const PrinterFilterAppliedEvent& evt);

public:
    void RefreshPrinterList(int focusOnIndex) const;
    std::shared_ptr<PrinterHub::Core::PrinterHubContext>& GetPrinterHubContext();
    afx_msg void OnBnClickedSwitchShowAll();
};
