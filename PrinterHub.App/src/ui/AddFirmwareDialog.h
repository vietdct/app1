#pragma once
#include "afxdialogex.h"
#include <memory>

namespace PrinterHub::Core {
	class PrinterHubContext;
}

namespace PrinterHub::App {
	class AddFirmwareController;
}

// AddFirmwareDialog dialog

class AddFirmwareDialog : public CDialogEx
{
	DECLARE_DYNAMIC(AddFirmwareDialog)

public:
	AddFirmwareDialog(PrinterHub::Core::PrinterHubContext& context, CWnd* pParent = nullptr);   // standard constructor
	virtual ~AddFirmwareDialog();

	virtual void OnFinalRelease();
private:
	std::unique_ptr<PrinterHub::App::AddFirmwareController> m_controller;
	CString m_firmwarename;
	CString m_firmwareversion;
	CString m_sizebyte;
	CComboBox m_brandComboBox;

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ADD_FIRMWARE_DIALOG };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()
	DECLARE_DISPATCH_MAP()
	DECLARE_INTERFACE_MAP()
public:
	afx_msg void OnBnClickedAddfirmware();
	PrinterHub::Core::BrandName GetSelectedBrand() const;
};
