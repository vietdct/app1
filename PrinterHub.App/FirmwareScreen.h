#pragma once
#include "afxdialogex.h"
#include "core/PrinterHubContext.h"
#include "ui/AddFirmwareDialog.h"

#include "ViewModel/FirmwareVM.h"

// FirmwareScreen dialog

class FirmwareScreen : public CDialogEx
{
	DECLARE_DYNAMIC(FirmwareScreen)

public:
	FirmwareScreen(PrinterHub::Core::PrinterHubContext& context, CWnd* pParent = nullptr);
	virtual ~FirmwareScreen();

	virtual void OnFinalRelease();

	// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_PRINTERHUBAPP_FIRMWARE };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()
	DECLARE_DISPATCH_MAP()
	DECLARE_INTERFACE_MAP()
public:
	CListCtrl m_printerListCtrlFirmware;
	afx_msg void OnGetdispinfoListFirmware(NMHDR* pNMHDR, LRESULT* pResult);
private:
	int m_cacheRow;
	void RefreshFirmwareList();
	void RefreshFirmwareList(int focusOnIndex);
	PrinterHub::App::FirmwareVM m_cacheFirmware;
	PrinterHub::Core::PrinterHubContext& m_printerHubContext;
	EventBus::Receiver m_receiver;
public:
	afx_msg void OnBnClickedAddnewfirmware();
	void OnFirmwareAdded(const OnFirmwareAddedEvent& evt);
};
