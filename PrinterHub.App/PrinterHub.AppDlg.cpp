// PrinterHub.AppDlg.cpp : implementation file
//

#include "pch.h"
#include "framework.h"
#include "PrinterHub.App.h"
#include "PrinterHub.AppDlg.h"
#include "afxdialogex.h"
#include "Common/Common.h"
#include "core/EventBus.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

#include "Events/DefinedEvent.h"
#include <FirmwareScreen.h>

#include "Logic/Serializer/PrinterDataSerializer.h"
#include "ui/AddPrinterDialog.h"


// CAboutDlg dialog used for App About

class CAboutDlg : public CDialogEx
{
public:
    CAboutDlg();

    // Dialog Data
#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_ABOUTBOX };
#endif

protected:
    virtual void DoDataExchange(CDataExchange* pDX); // DDX/DDV support

    // Implementation
protected:
    DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CPrinterHubAppDlg dialog


CPrinterHubAppDlg::CPrinterHubAppDlg(CWnd* pParent /*=nullptr*/)
    : CDialogEx(IDD_PRINTERHUBAPP_DIALOG, pParent)
{
    m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CPrinterHubAppDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Text(pDX, IDC_TXT_TEST, m_editSearchTxt);
    DDX_Control(pDX, IDC_TXT_TEST, m_editSearch);
    DDX_Control(pDX, IDC_LIST_SUGGESTIONS, m_listSuggestions);
    DDX_Control(pDX, IDC_LIST_PRINTER, m_printerListCtrl);
    DDX_Control(pDX, IDC_SWITCH_SHOW_ALL, m_switchCtrl);
}

BEGIN_MESSAGE_MAP(CPrinterHubAppDlg, CDialogEx)
    ON_WM_SYSCOMMAND()
    ON_WM_PAINT()
    ON_WM_QUERYDRAGICON()
    ON_NOTIFY(LVN_GETDISPINFO, IDC_LIST_PRINTER, &CPrinterHubAppDlg::OnGetdispinfoListPrinter)
    ON_NOTIFY(NM_RCLICK, IDC_LIST_PRINTER, &CPrinterHubAppDlg::OnRclickListPrinter)
    ON_NOTIFY(LVN_COLUMNCLICK, IDC_LIST_PRINTER, &CPrinterHubAppDlg::OnColumnClick)
    ON_EN_CHANGE(IDC_TXT_TEST, &CPrinterHubAppDlg::OnEnChangeTxtTest)
    ON_BN_CLICKED(IDC_BUTTONFW, &CPrinterHubAppDlg::OnBnClickedButtonfw)
    ON_BN_CLICKED(IDC_BUTTON_CLEAR, &CPrinterHubAppDlg::OnBnClickedButtonClear)
    ON_WM_TIMER()
    //ON_BN_CLICKED(IDC_BUTTON1, &CPrinterHubAppDlg::OnBnClickedNew)
    ON_BN_CLICKED(ID_TOOLBAR_ADD, &CPrinterHubAppDlg::OnBnClickedNew)
    ON_BN_CLICKED(ID_TOOLBAR_OPEN, &CPrinterHubAppDlg::OnBnClickedOpen)
    ON_BN_CLICKED(ID_TOOLBAR_SAVE, &CPrinterHubAppDlg::OnBnClickedSave)
    ON_BN_CLICKED(ID_TOOLBAR_UNDO, &CPrinterHubAppDlg::OnBnClickedUndo)
    ON_BN_CLICKED(ID_TOOLBAR_REDO, &CPrinterHubAppDlg::OnBnClickedRedo)
    ON_BN_CLICKED(ID_MENU_UPDATEFIRMWARE, &CPrinterHubAppDlg::OnBnClickedUpgradeFw)
    ON_BN_CLICKED(ID_MENU_EDITPRINTERINFO, &CPrinterHubAppDlg::OnBnClickedEditPrinter)
    ON_BN_CLICKED(ID_MENU_DELETEPRINTER, &CPrinterHubAppDlg::OnBnClickedDeletePrinter)
    ON_COMMAND_RANGE(ID_FILE_EXIT, ID_ABOUT, &CPrinterHubAppDlg::OnMenuBarCommand)
    ON_BN_CLICKED(IDC_SWITCH_SHOW_ALL, &CPrinterHubAppDlg::OnBnClickedSwitchShowAll)
END_MESSAGE_MAP()

void CPrinterHubAppDlg::LoadData() const
{
    if (m_toolbarControl)
    {
        m_toolbarControl->HandleOpenFile();
    }
}

BOOL CPrinterHubAppDlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
    ASSERT(IDM_ABOUTBOX < 0xF000);

    m_context = std::make_shared<PrinterHub::Core::PrinterHubContext>();

    CMenu* pSysMenu = GetSystemMenu(FALSE);
    if (pSysMenu != nullptr)
    {
        BOOL bNameValid;
        CString strAboutMenu;
        bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
        ASSERT(bNameValid);
        if (!strAboutMenu.IsEmpty())
        {
            pSysMenu->AppendMenu(MF_SEPARATOR);
            pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
        }
    }

    // Set the icon for this dialog
    SetIcon(m_hIcon, TRUE); // Set big icon
    SetIcon(m_hIcon, FALSE); // Set small icon

    // Create loading indicator component
    m_loadingIndicator = std::make_unique<PrinterHub::App::LoadingIndicator>(
        this,
        IDC_STATIC_LOADING);
    m_loadingIndicator->Initialize();

    // Create controller for search functionality (after loading indicator is created)
    m_searchController = std::make_unique<PrinterHub::App::SmartSearchController>(
        m_editSearch,
        m_listSuggestions,
        *m_context,
        *m_loadingIndicator);

    // Set initial search text
    m_editSearchTxt = _T("Loading printer information...");

    m_listPresenter = std::make_unique<PrinterHub::App::PrinterListPresenter>(
        m_printerListCtrl,
        *m_context
    );
    m_listPresenter->Initialize();

    // Subscribe to events
    m_receiver.Listen<PrinterFilterAppliedEvent>(this, &CPrinterHubAppDlg::OnPrinterFilterApplied);
    m_receiver.Listen<UnSaveChangedEvent>([this](const auto& evt)
    {
        this->UpdateTitle(true);
    });
    m_receiver.Listen<SaveAllChangedEvent>([this](const auto& evt)
    {
        this->UpdateTitle(false);
    });

    // Initialize printer data with callback
    m_context->OnPrinterInitialized([this]()
    {
        LOG_INFO("Printer initialized callback called.");
        m_listPresenter->RefreshPrinterList();
    });
    m_context->Initialize();

    m_toolbarControl = std::make_unique<PrinterHub::App::ToolBarController>(this, m_context);
    m_toolbarControl->Initialize();

    m_menuManager = std::make_unique<PrinterHub::App::CMenuManager>(m_context);
    m_menuManager->CreateMenuBar(this);

    LoadData();
    
    GetWindowText(m_strBaseTitle);
    UpdateData(FALSE);
    return TRUE;
}

void CPrinterHubAppDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
    if ((nID & 0xFFF0) == IDM_ABOUTBOX)
    {
        CAboutDlg dlgAbout;
        dlgAbout.DoModal();
    }
    else
    {
        CDialogEx::OnSysCommand(nID, lParam);
    }
}

void CPrinterHubAppDlg::OnPaint()
{
    CPaintDC dc(this); // device context for painting

    if (IsIconic())
    {
        SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

        // Center icon in client rectangle
        int cxIcon = GetSystemMetrics(SM_CXICON);
        int cyIcon = GetSystemMetrics(SM_CYICON);
        CRect rect;
        GetClientRect(&rect);
        int x = (rect.Width() - cxIcon + 1) / 2;
        int y = (rect.Height() - cyIcon + 1) / 2;

        // Draw the icon
        dc.DrawIcon(x, y, m_hIcon);
    }
    else
    {
        CDialogEx::OnPaint();
    }
}

void CPrinterHubAppDlg::RefreshPrinterList(int focusOnIndex) const
{
    if (m_listPresenter)
    {
        m_listPresenter->RefreshPrinterList(focusOnIndex);
    }
}

std::shared_ptr<PrinterHub::Core::PrinterHubContext>& CPrinterHubAppDlg::GetPrinterHubContext()
{
    return m_context;
}

void CPrinterHubAppDlg::OnPrinterFilterApplied(const PrinterFilterAppliedEvent& evt)
{
    if (m_listPresenter)
    {
        m_listPresenter->OnFilterApplied(evt);
    }
    if (m_loadingIndicator)
    {
        m_loadingIndicator->StopLoading();
    }
}

HCURSOR CPrinterHubAppDlg::OnQueryDragIcon()
{
    return static_cast<HCURSOR>(m_hIcon);
}

void CPrinterHubAppDlg::OnGetdispinfoListPrinter(NMHDR* pNMHDR, LRESULT* pResult)
{
    if (m_listPresenter)
    {
        m_listPresenter->HandleGetDispInfo(reinterpret_cast<NMLVDISPINFO*>(pNMHDR));
        //LOG_INFO("GetDispInfo called.");
    }
    *pResult = 0;
}

void CPrinterHubAppDlg::SortByColumn(int column)
{
    if (m_listPresenter)
    {
        m_listPresenter->SortBy(column);
    }
}

void CPrinterHubAppDlg::OnColumnClick(
    NMHDR* pNMHDR,
    LRESULT* pResult)
{
    auto* pNMLV =
        reinterpret_cast<LPNMLISTVIEW>(pNMHDR);

    int column = pNMLV->iSubItem;

    SortByColumn(column);

    *pResult = 0;
}

void CPrinterHubAppDlg::OnRclickListPrinter(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
    int nIndex = pNMItemActivate->iItem;

    if (nIndex != -1)
    {
        m_printerListCtrl.SetItemState(nIndex, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);

        CMenu menu;
        if (menu.LoadMenu(IDR_PRINTER_MENU))
        {
            if (CMenu* pSubMenu = menu.GetSubMenu(0))
            {
                CPoint mousePos;
                GetCursorPos(&mousePos);

                pSubMenu->TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, mousePos.x, mousePos.y, this);
                m_listPresenter->SetSelectedPrinterIndex(nIndex);
            }
        }
    }
    *pResult = 0;
}

void CPrinterHubAppDlg::OnBnClickedUpgradeFw()
{
    if (m_listPresenter)
    {
        m_listPresenter->OpenUpdateFirmwareDialog();
    }
}

void CPrinterHubAppDlg::OnBnClickedEditPrinter()
{
    if (m_listPresenter)
    {
        m_listPresenter->OpenEditPrinterDialog();
    }
}

void CPrinterHubAppDlg::OnBnClickedDeletePrinter()
{
    if (m_listPresenter)
    {
        m_listPresenter->OpenDeletePrinterDialog();
    }
}

void CPrinterHubAppDlg::OnEnChangeTxtTest()
{
    if (m_searchController)
    {
        m_searchController->HandleSearchTextChanged();
    }
}

BOOL CPrinterHubAppDlg::PreTranslateMessage(MSG* pMsg)
{
    if (pMsg->message == WM_KEYDOWN && m_searchController && m_searchController->IsSuggestionsVisible())
    {
        if (m_searchController->HandleKeyPress(static_cast<int>(pMsg->wParam)))
        {
            return TRUE;
        }
    }
    return CDialogEx::PreTranslateMessage(pMsg);
}

void CPrinterHubAppDlg::OnTimer(UINT_PTR nIDEvent)
{
    if (m_loadingIndicator)
    {
        m_loadingIndicator->HandleTimer();
    }
    CDialogEx::OnTimer(nIDEvent);
}

void CPrinterHubAppDlg::OnBnClickedButtonfw()
{
    //tanndn is trying to create FirmwareScreen here
    FirmwareScreen firmwareScreen(*m_context);
    firmwareScreen.DoModal();
}

void CPrinterHubAppDlg::OnBnClickedButtonClear()
{
    m_context->printer_manager()->CancelFiltering();
    m_editSearch.SetWindowTextW(_T(""));
    if (m_listPresenter)
    {
        m_listPresenter->RefreshPrinterList();
    }
}

void CPrinterHubAppDlg::OnBnClickedNew()
{
    if (m_toolbarControl)
    {
        m_toolbarControl->HandleNewPrinter();
    }
}

void CPrinterHubAppDlg::OnBnClickedOpen()
{
    if (m_toolbarControl)
    {
        m_toolbarControl->HandleOpenFile();
    }
}

void CPrinterHubAppDlg::OnBnClickedSave()
{
    if (m_toolbarControl)
    {
        m_toolbarControl->HandleSaveFile();
    }
}

void CPrinterHubAppDlg::OnBnClickedUndo()
{
    if (m_toolbarControl)
    {
        m_toolbarControl->HandleUndo();
    }
}

void CPrinterHubAppDlg::OnBnClickedRedo()
{
    if (m_toolbarControl)
    {
        m_toolbarControl->HandleRedo();
    }
}

void CPrinterHubAppDlg::OnMenuBarCommand(UINT commandId)
{
    if (m_menuManager)
    {
        m_menuManager->Execute(commandId);
    }
}

void CPrinterHubAppDlg::UpdateTitle(BOOL bIsDirty)
{
    if (bIsDirty)
    {
        SetWindowText(m_strBaseTitle + _T(" - (Unsave changed)"));
    }
    else
    {
        SetWindowText(m_strBaseTitle );
    }
}

void CPrinterHubAppDlg::OnBnClickedSwitchShowAll()
{
    m_listPresenter->SetShowRetired(m_switchCtrl.GetState());
}
