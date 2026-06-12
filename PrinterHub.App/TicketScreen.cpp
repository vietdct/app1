// TicketScreen.cpp : implementation file
//

#include "pch.h"
#include "PrinterHub.App.h"
#include "afxdialogex.h"
#include "TicketScreen.h"



// TicketScreen dialog

IMPLEMENT_DYNAMIC(TicketScreen, CDialogEx)

TicketScreen::TicketScreen(PrinterHub::Core::PrinterHubContext& context, CWnd* pParent /*=nullptr*/)
    : CDialogEx(IDD_TICKET_SCREEN, pParent)
    , m_printerHubContext(context)
{

}

TicketScreen::~TicketScreen()
{
}

void TicketScreen::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_TICKET, m_listTicket);
}

BOOL TicketScreen::OnInitDialog()
{
    CDialogEx::OnInitDialog();
    m_listTicket.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_DOUBLEBUFFER);
    m_listTicket.InsertColumn(0, _T("Printer"), LVCFMT_LEFT, 100);
    m_listTicket.InsertColumn(1, _T("Description"), LVCFMT_LEFT, 150);
    m_listTicket.InsertColumn(2, _T("Created At"), LVCFMT_LEFT, 150);
    m_listTicket.InsertColumn(3, _T("Priority"), LVCFMT_LEFT, 150);
    m_listTicket.SetItemCount(0);

    m_receiver.Listen<OnTicketAddedEvent>(this, &TicketScreen::OnTicketAdded);
    UpdateData(FALSE);
    RefreshTicketList();
    return TRUE;
}

void TicketScreen::OnTicketAdded(const OnTicketAddedEvent& evt)
{
    AfxMessageBox(_T("Create new ticket successfully!"));
    int lastIndex = static_cast<int>(m_printerHubContext.ticket_service()->GetTicketCount()) - 1;
    RefreshTicketList(lastIndex);
}

void TicketScreen::RefreshTicketList()
{
    m_listTicket.SetItemCount(static_cast<int>(m_printerHubContext.ticket_service()->GetTicketCount()));
    m_listTicket.SetItemState(0, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
    UpdateData(FALSE);
}

void TicketScreen::RefreshTicketList(int focusOnIndex)
{
    int totalItemCount = static_cast<int>(m_printerHubContext.ticket_service()->GetTicketCount());
    m_listTicket.SetItemCount(totalItemCount);
    m_listTicket.SetItemState(focusOnIndex, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
    m_listTicket.EnsureVisible(focusOnIndex, FALSE);
    m_listTicket.SetFocus();
    m_cacheRow = -1; // Invalidate cache
}

void TicketScreen::OnGetdispinfoListTicket(NMHDR* pNMHDR, LRESULT* pResult)
{
    NMLVDISPINFO* pDispInfo = reinterpret_cast<NMLVDISPINFO*>(pNMHDR);

    LVITEM* pItem = &(pDispInfo->item);

    auto ticketService = m_printerHubContext.ticket_service();
	auto printerManager = m_printerHubContext.printer_manager();

    if (pItem->mask & LVIF_TEXT)
    {
        int row = pItem->iItem;
        int col = pItem->iSubItem;


        if (m_cacheRow != row)
        {
            if (const auto& ticket = ticketService->GetAt(row))
            {
                m_cacheTicket = PrinterHub::App::TicketVM(*ticket);
                
                CString printerId = m_cacheTicket.affectedPrinterId;
                std::string printerIdStr(CT2A(printerId.GetString()));
                CString printerNameCStr;
                auto printer = printerManager->GetPrinterById(printerIdStr);
                if (printer != nullptr)
                {
                    printerNameCStr = PrinterHub::App::Common::ToCString(printer->GetModel());
                }
                m_cacheTicket.printerName = printerNameCStr;
                
                m_cacheRow = row;
            }
            else
            {
                m_cacheTicket = PrinterHub::App::TicketVM();
            }
        }
		

        switch (col)
        {
		case 0:
			lstrcpyn(pItem->pszText, m_cacheTicket.printerName, pItem->cchTextMax);
			break;
        case 1:
            lstrcpyn(pItem->pszText, m_cacheTicket.description, pItem->cchTextMax);
            break;
        case 2:
            lstrcpyn(pItem->pszText, m_cacheTicket.createdAt, pItem->cchTextMax);
            break;
        case 3:
            lstrcpyn(pItem->pszText, m_cacheTicket.priority, pItem->cchTextMax);
            break;
        default:
            break;
        }

        *pResult = 0;
        return;
    }
    *pResult = 0;
}


BEGIN_MESSAGE_MAP(TicketScreen, CDialogEx)
    ON_NOTIFY(LVN_GETDISPINFO, IDC_LIST_TICKET, &TicketScreen::OnGetdispinfoListTicket)
END_MESSAGE_MAP()


// TicketScreen message handlers
