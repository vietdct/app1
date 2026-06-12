// UpdateFirmwareScreen.cpp : implementation file
//

#include "pch.h"
#include "PrinterHub.App.h"
#include "afxdialogex.h"
#include "UpdateFirmwareScreen.h"
#include "controllers/UpdateFirmwareController.h"

// UpdateFirmwareScreen dialog

IMPLEMENT_DYNAMIC(UpdateFirmwareScreen, CDialogEx)

UpdateFirmwareScreen::UpdateFirmwareScreen(PrinterHub::Core::PrinterHubContext& context, int m_selectedPrinterIndex, CWnd* pParent)
	: CDialogEx(IDD_UPDATE_FIRMWARE, pParent), m_controller(std::make_unique<PrinterHub::App::UpdateFirmwareController>(context, m_selectedPrinterIndex)), m_firmwareSelected(-1)
{
}

UpdateFirmwareScreen::~UpdateFirmwareScreen()
{
}

void UpdateFirmwareScreen::RefreshListView()
{
    m_historyFirmwareList.SetItemCount(m_controller->GetHistoryCount());
    bool isInService = m_controller->IsPrinterInService();
    bool bIsInteractive = m_firmwareSelected != CB_ERR && !isInService;
    if (isInService)
    {
        m_okButton.SetText(_T("Upgrading..."));
    }
    else
    {
        m_okButton.SetText(_T("Upgrade"));
    }
    m_okButton.SetInteractive(bIsInteractive);
    UpdateData(FALSE);
}

void UpdateFirmwareScreen::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_LIST_HISTORY_FIRMWARE, m_historyFirmwareList);
	DDX_Control(pDX, IDC_TXT_MODEL_PRINTER, c_model);
    DDX_Control(pDX, IDC_TXT_BRAND_PRINTER, c_brand);
    DDX_Control(pDX, IDC_TXT_FIRMWARE_VERSION, c_version);
	DDX_Control(pDX, IDC_COMBO_UPDATE_FIRMWARE, m_brandComboBox);
}

BOOL UpdateFirmwareScreen::OnInitDialog()
{
    CDialogEx::OnInitDialog();
    m_historyFirmwareList.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_DOUBLEBUFFER);
    m_historyFirmwareList.InsertColumn(0, _T("Name"), LVCFMT_LEFT, 150);
    m_historyFirmwareList.InsertColumn(1, _T("Version"), LVCFMT_LEFT, 100);
    m_historyFirmwareList.InsertColumn(2, _T("Bytes"), LVCFMT_LEFT, 150);

    m_historyFirmwareList.SetItemCount(0);

    c_model.SetWindowText(m_controller->GetPrinterModel().c_str());
    c_brand.SetWindowText(m_controller->GetPrinterBrand().c_str());

    for (const auto& name : m_controller->GetFirmwareNamesByBrand())
    {
        m_brandComboBox.AddString(name.c_str());
    }
    
    m_controller->SetOnPrinterChangedCallback([this]() {
        RefreshListView();
    });
    m_okButton.Initialize(ID_BUTTON_SUBMIT , this, [this]() { OnBnClickedOk(); }, PrinterHub::App::ButtonStyle::Primary, _T("Upgrade") );
    m_okButton.SetInteractive(false);
    m_cancelButton.Initialize(IDCANCEL , this, [this]() { OnCancel(); }, PrinterHub::App::ButtonStyle::Danger, _T("Exit") );
    RefreshListView();
    return TRUE;
}


BEGIN_MESSAGE_MAP(UpdateFirmwareScreen, CDialogEx)
    ON_CBN_SELCHANGE(IDC_COMBO_UPDATE_FIRMWARE, &UpdateFirmwareScreen::OnCbnSelchangeComboUpdateFirmware)
    ON_NOTIFY(LVN_GETDISPINFO, IDC_LIST_HISTORY_FIRMWARE, &UpdateFirmwareScreen::OnGetdispinfoListFirmware)
END_MESSAGE_MAP()


// UpdateFirmwareScreen message handlers

void UpdateFirmwareScreen::OnCbnSelchangeComboUpdateFirmware()
{
    m_firmwareSelected = m_brandComboBox.GetCurSel();
    if (m_firmwareSelected != CB_ERR)
    {
        c_version.SetWindowText(m_controller->GetFirmwareVersionAt(m_firmwareSelected).c_str());
    }
    RefreshListView();
}

int UpdateFirmwareScreen::getSelectedIndex() const
{
    int nSel = m_brandComboBox.GetCurSel();

    if (nSel != CB_ERR)
    {
		return nSel;
    }

    return CB_ERR;
}
void UpdateFirmwareScreen::OnBnClickedOk()
{
    if (getSelectedIndex() == CB_ERR) {
        AfxMessageBox(_T("Please choose the suitable firmware to upgrade!"));
        return;
    }

    int result = AfxMessageBox(
        _T("Are you sure you want to upgrade firmware this printer?"),
        MB_YESNO | MB_ICONQUESTION
    );

    if (result == IDYES) {
        m_controller->UpgradeFirmware(getSelectedIndex());
        m_okButton.SetInteractive(false);
        return;
    }
}

void UpdateFirmwareScreen::OnGetdispinfoListFirmware(NMHDR* pNMHDR, LRESULT* pResult)
{
    NMLVDISPINFO* pDispInfo = reinterpret_cast<NMLVDISPINFO*>(pNMHDR);

    LVITEM* pItem = &(pDispInfo->item);
    if (pItem->mask & LVIF_TEXT)
    {
        int row = pItem->iItem;
        int col = pItem->iSubItem;


        if (m_cacheRow != row)
        {
            m_cacheFirmware = m_controller->GetHistoryItemAt(row);
            m_cacheRow = row;
        }

        switch (col)
        {
        case 0:
            lstrcpyn(pItem->pszText, m_cacheFirmware.name, pItem->cchTextMax);
            break;
        case 1:
            lstrcpyn(pItem->pszText, m_cacheFirmware.version, pItem->cchTextMax);
            break;
        case 2:
            lstrcpyn(pItem->pszText, m_cacheFirmware.size_bytes, pItem->cchTextMax);
            break;
        default:
            break;
        }

        *pResult = 0;
        return;
    }
    *pResult = 0;
}