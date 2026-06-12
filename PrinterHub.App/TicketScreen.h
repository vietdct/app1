#pragma once
#include "afxdialogex.h"
#include <ViewModel/TicketVM.h>


// TicketScreen dialog

class TicketScreen : public CDialogEx
{
	DECLARE_DYNAMIC(TicketScreen)

public:
	TicketScreen(PrinterHub::Core::PrinterHubContext& context, CWnd* pParent = nullptr);   // standard constructor
	virtual ~TicketScreen();
	void OnTicketAdded(const OnTicketAddedEvent& evt);
	afx_msg void OnGetdispinfoListTicket(NMHDR* pNMHDR, LRESULT* pResult);

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_TICKET_SCREEN };
#endif

private:
	PrinterHub::Core::PrinterHubContext& m_printerHubContext;
	CListCtrl m_listTicket;
	EventBus::Receiver m_receiver;
	PrinterHub::App::TicketVM m_cacheTicket;
	int m_cacheRow;
	void RefreshTicketList();
	void RefreshTicketList(int focusOnIndex);
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()
};
