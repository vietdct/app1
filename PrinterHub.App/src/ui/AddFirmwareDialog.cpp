// AddFirmwareDialog.cpp : implementation file
//

#include "pch.h"
#include "PrinterHub.App.h"
#include "afxdialogex.h"
#include "AddFirmwareDialog.h"
#include "Common/Common.h"
#include "AddPrinterDialog.h"
#include "controllers/MakeComboBoxService.h"
#include "controllers/AddFirmwareController.h"


// AddFirmwareDialog dialog

IMPLEMENT_DYNAMIC(AddFirmwareDialog, CDialogEx)

AddFirmwareDialog::AddFirmwareDialog(PrinterHub::Core::PrinterHubContext& context, CWnd* pParent)
	: CDialogEx(IDD_ADD_FIRMWARE_DIALOG, pParent), m_controller(std::make_unique<PrinterHub::App::AddFirmwareController>(context))
{
#ifndef _WIN32_WCE
	EnableActiveAccessibility();
#endif

	EnableAutomation();

}

AddFirmwareDialog::~AddFirmwareDialog()
{
}

BOOL AddFirmwareDialog::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	PrinterHub::App::MakeComboBoxService serivce;
	serivce.FillComboBox(m_brandComboBox, m_controller->GetBrands());
	return TRUE;
}

void AddFirmwareDialog::OnFinalRelease()
{
	// When the last reference for an automation object is released
	// OnFinalRelease is called.  The base class will automatically
	// deletes the object.  Add additional cleanup required for your
	// object before calling the base class.

	CDialogEx::OnFinalRelease();
}

void AddFirmwareDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_FIRMWARE_NAME, m_firmwarename);
	DDX_Text(pDX, IDC_EDIT_FIRMWARE_VERSION, m_firmwareversion);
	DDX_Text(pDX, IDC_EDIT_SIZE_BYTES, m_sizebyte);
	DDX_Control(pDX, IDC_COMBO_FIRMWARE_BRAND, m_brandComboBox);
}

void AddFirmwareDialog::OnBnClickedAddfirmware()
{
	UpdateData(TRUE);
	if (!m_controller->AddFirmware(m_firmwarename, m_firmwareversion, m_sizebyte, m_brandComboBox.GetCurSel()))
	{
		AfxMessageBox(_T("Invalid firmware information."));
		return;
	}
}

PrinterHub::Core::BrandName AddFirmwareDialog::GetSelectedBrand() const
{
	int nSel = m_brandComboBox.GetCurSel();

	if (nSel != CB_ERR)
	{
		return m_controller->GetBrandAt(nSel);
	}

	return EMPTY_STR;
}

BEGIN_MESSAGE_MAP(AddFirmwareDialog, CDialogEx)
	ON_BN_CLICKED(ID_ADDFIRMWARE, &AddFirmwareDialog::OnBnClickedAddfirmware)
END_MESSAGE_MAP()

BEGIN_DISPATCH_MAP(AddFirmwareDialog, CDialogEx)
END_DISPATCH_MAP()

// Note: we add support for IID_IAddFirmwareDialog to support typesafe binding
//  from VBA.  This IID must match the GUID that is attached to the
//  dispinterface in the .IDL file.

// {9afa2574-94dd-47b1-8807-fae5095a94f7}
static const IID IID_IAddFirmwareDialog =
{0x9afa2574,0x94dd,0x47b1,{0x88,0x07,0xfa,0xe5,0x09,0x5a,0x94,0xf7}};

BEGIN_INTERFACE_MAP(AddFirmwareDialog, CDialogEx)
	INTERFACE_PART(AddFirmwareDialog, IID_IAddFirmwareDialog, Dispatch)
END_INTERFACE_MAP()


// AddFirmwareDialog message handlers
