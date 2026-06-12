#pragma once
#include "afxdialogex.h"
#include "components/CActionButton.h"
#include <memory>

#include "components/SwitchControl/CSwitchCtrl.h"

namespace PrinterHub::Core {
	class PrinterHubContext;
	class Printer;
	struct PrinterChangedEvent;
}

namespace PrinterHub::App {
	class AddPrinterController;
}

// AddPrinterDialog dialog

class AddPrinterDialog : public CDialogEx
{
	DECLARE_DYNAMIC(AddPrinterDialog)

public:
	AddPrinterDialog(PrinterHub::Core::PrinterHubContext& context, std::shared_ptr<PrinterHub::Core::Printer> printer = nullptr,CWnd* pParent = nullptr );   // standard constructor
	virtual ~AddPrinterDialog();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ADD_PRINTER_DIALOG };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	void SetupForEditing();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()
private:
	std::unique_ptr<PrinterHub::App::AddPrinterController> m_controller;
	CString m_model;
	CComboBox m_status;
	CComboBox m_brandComboBox;
	CSpinButtonCtrl m_spinQuantity; 
    int m_nQuantity;
	PrinterHub::App::CActionButton m_okButton;
	
	afx_msg std::string GetSelectedComboBox(const CComboBox& comboBox) const;
public:
	void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
};
