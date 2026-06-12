// FirmwareScreen.cpp : implementation file
//

#include "pch.h"
#include "PrinterHub.App.h"
#include "afxdialogex.h"
#include "FirmwareScreen.h"
#include "resource.h"
#include <PrinterHub.AppDlg.h>


// FirmwareScreen dialog

IMPLEMENT_DYNAMIC(FirmwareScreen, CDialogEx)

FirmwareScreen::FirmwareScreen(PrinterHub::Core::PrinterHubContext& context, CWnd* pParent /*=nullptr*/)
    : CDialogEx(IDD_PRINTERHUBAPP_FIRMWARE, pParent)
    , m_printerHubContext(context)
{
#ifndef _WIN32_WCE
    EnableActiveAccessibility();
#endif

    EnableAutomation();

}

FirmwareScreen::~FirmwareScreen()
{
}

void FirmwareScreen::OnFinalRelease()
{
    // When the last reference for an automation object is released
    // OnFinalRelease is called.  The base class will automatically
    // deletes the object.  Add additional cleanup required for your
    // object before calling the base class.

    CDialogEx::OnFinalRelease();
}

void FirmwareScreen::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_LIST_FIRMWARE, m_printerListCtrlFirmware);
}

BOOL FirmwareScreen::OnInitDialog()
{
    CDialogEx::OnInitDialog();
    m_printerListCtrlFirmware.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_DOUBLEBUFFER);
    m_printerListCtrlFirmware.InsertColumn(0, _T("Name"), LVCFMT_LEFT, 100);
    m_printerListCtrlFirmware.InsertColumn(1, _T("Version"), LVCFMT_LEFT, 100);
    m_printerListCtrlFirmware.InsertColumn(2, _T("Bytes"), LVCFMT_LEFT, 100);
    m_printerListCtrlFirmware.InsertColumn(3, _T("Brand"), LVCFMT_LEFT, 100);
    m_printerListCtrlFirmware.SetItemCount(0);

    m_receiver.Listen<OnFirmwareAddedEvent>(this, &FirmwareScreen::OnFirmwareAdded);
    UpdateData(FALSE);
    RefreshFirmwareList();
    return TRUE;
}

void FirmwareScreen::OnFirmwareAdded(const OnFirmwareAddedEvent& evt)
{
    if (!evt.status) {
        AfxMessageBox(_T("Firmware has contain in system!"));
        evt.status = true;
    }
    int lastIndex = static_cast<int>(m_printerHubContext.firmware_manager()->GetFirmwareCount()) - 1;
    RefreshFirmwareList(lastIndex);
}

void FirmwareScreen::OnGetdispinfoListFirmware(NMHDR* pNMHDR, LRESULT* pResult)
{
    NMLVDISPINFO* pDispInfo = reinterpret_cast<NMLVDISPINFO*>(pNMHDR);

    LVITEM* pItem = &(pDispInfo->item);

    auto firmwareManager = m_printerHubContext.firmware_manager();

    if (pItem->mask & LVIF_TEXT)
    {
        int row = pItem->iItem;
        int col = pItem->iSubItem;


        if (m_cacheRow != row)
        {
            if (const auto& printer = firmwareManager->GetAt(row))
            {
                m_cacheFirmware = PrinterHub::App::FirmwareVM(*printer);
                m_cacheRow = row;
            }
            else
            {
                m_cacheFirmware = PrinterHub::App::FirmwareVM();
            }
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
        case 3:
            lstrcpyn(pItem->pszText, m_cacheFirmware.brand, pItem->cchTextMax);
            break;
        default:
            break;
        }

        *pResult = 0;
        return;
    }
    *pResult = 0;
}

void FirmwareScreen::RefreshFirmwareList()
{
    m_printerListCtrlFirmware.SetItemCount(static_cast<int>(m_printerHubContext.firmware_manager()->GetFirmwareCount()));
    m_printerListCtrlFirmware.SetItemState(0, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
    UpdateData(FALSE);
}

void FirmwareScreen::RefreshFirmwareList(int focusOnIndex)
{
    int totalItemCount = static_cast<int>(m_printerHubContext.firmware_manager()->GetFirmwareCount());
    m_printerListCtrlFirmware.SetItemCount(totalItemCount);
    m_printerListCtrlFirmware.SetItemState(focusOnIndex, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
    m_printerListCtrlFirmware.EnsureVisible(focusOnIndex, FALSE);
    m_printerListCtrlFirmware.SetFocus();
    m_cacheRow = -1; // Invalidate cache
}

BEGIN_MESSAGE_MAP(FirmwareScreen, CDialogEx)
    ON_NOTIFY(LVN_GETDISPINFO, IDC_LIST_FIRMWARE, &FirmwareScreen::OnGetdispinfoListFirmware)
    ON_BN_CLICKED(IDADDNEWFIRMWARE, &FirmwareScreen::OnBnClickedAddnewfirmware)
END_MESSAGE_MAP()

BEGIN_DISPATCH_MAP(FirmwareScreen, CDialogEx)
END_DISPATCH_MAP()

// Note: we add support for IID_IFirmwareScreen to support typesafe binding
//  from VBA.  This IID must match the GUID that is attached to the
//  dispinterface in the .IDL file.

// {00e1940d-235c-41a5-a0a4-e01d25a7736a}
static const IID IID_IFirmwareScreen =
{ 0x00e1940d,0x235c,0x41a5,{0xa0,0xa4,0xe0,0x1d,0x25,0xa7,0x73,0x6a} };

BEGIN_INTERFACE_MAP(FirmwareScreen, CDialogEx)
    INTERFACE_PART(FirmwareScreen, IID_IFirmwareScreen, Dispatch)
END_INTERFACE_MAP()


// FirmwareScreen message handlers

void FirmwareScreen::OnBnClickedAddnewfirmware()
{
    AddFirmwareDialog dlg(m_printerHubContext, this);
    auto result = dlg.DoModal();
    if (result == IDOK)
    {
        UpdateData(FALSE);
    }
}
