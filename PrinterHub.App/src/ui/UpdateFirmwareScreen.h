#pragma once
#include "afxdialogex.h"
#include "ViewModel/FirmwareVM.h"
#include "ui/components/CActionButton.h"
#include <memory>

namespace PrinterHub::Core {
	class PrinterHubContext;
}

namespace PrinterHub::App {
	class UpdateFirmwareController;
}

// UpdateFirmwareScreen dialog

class UpdateFirmwareScreen : public CDialogEx
{
	DECLARE_DYNAMIC(UpdateFirmwareScreen)

public:
	CListCtrl m_historyFirmwareList;
	UpdateFirmwareScreen(PrinterHub::Core::PrinterHubContext& context, int m_selectedPrinterIndex, CWnd* pParent = nullptr);
	virtual ~UpdateFirmwareScreen();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_UPDATE_FIRMWARE };
#endif

protected:
	void RefreshListView();
	virtual BOOL OnInitDialog();
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
private:
	int m_cacheRow = -1;
	int m_firmwareSelected = -1;
	PrinterHub::App::FirmwareVM m_cacheFirmware;
	std::unique_ptr<PrinterHub::App::UpdateFirmwareController> m_controller;
	CStatic c_model;
	CStatic c_brand;
	CStatic c_version;
	CComboBox m_brandComboBox;
	PrinterHub::App::CActionButton m_okButton;
	PrinterHub::App::CActionButton m_cancelButton;
	
	int getSelectedIndex() const;
	
public:
	afx_msg void OnCbnSelchangeComboUpdateFirmware();
	afx_msg void OnBnClickedOk();
	afx_msg void OnGetdispinfoListFirmware(NMHDR* pNMHDR, LRESULT* pResult);
};
