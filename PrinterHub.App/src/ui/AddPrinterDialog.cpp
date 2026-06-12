// AddPrinterDialog.cpp : implementation file
//

#include "pch.h"
#include "PrinterHub.App.h"
#include "afxdialogex.h"
#include "AddPrinterDialog.h"


#include "Common/Common.h"
#include "controllers/MakeComboBoxService.h"
#include "controllers/AddPrinterController.h"


// AddPrinterDialog dialog

IMPLEMENT_DYNAMIC(AddPrinterDialog, CDialogEx)

AddPrinterDialog::AddPrinterDialog(PrinterHub::Core::PrinterHubContext& context,
                                   std::shared_ptr<PrinterHub::Core::Printer> printer, CWnd* pParent)
    : CDialogEx(IDD_ADD_PRINTER_DIALOG, pParent), m_controller(std::make_unique<PrinterHub::App::AddPrinterController>(context, printer))
{
}

AddPrinterDialog::~AddPrinterDialog()
{
}

void AddPrinterDialog::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_SPIN_WARRANTY, m_spinQuantity);
    DDX_Text(pDX, IDC_EDIT_WARRANTY, m_nQuantity);
    DDV_MinMaxInt(pDX, m_nQuantity, 0, 100);
    DDX_Text(pDX, IDC_EDIT_MODEL_NAME, m_model);
    DDX_Control(pDX, IDC_COMBO_BRAND, m_brandComboBox);
    DDX_Control(pDX, IDC_COMBO_STATUS, m_status);
}

void AddPrinterDialog::SetupForEditing()
{
    m_model = PrinterHub::App::Common::ToCString(m_controller->GetModel());
    m_nQuantity = m_controller->GetWarranty();
    UpdateData(FALSE);
    m_okButton.SetText(_T("Save"));
}

BOOL AddPrinterDialog::OnInitDialog()
{
    CDialogEx::OnInitDialog();
    // initialize warranty box
    m_spinQuantity.SetRange(0, 100);
    m_nQuantity = 12;
    UpdateData(FALSE);

    // initialize brand combobox
    PrinterHub::App::MakeComboBoxService serivce;

    m_controller->SetOnPrinterChangedCallback([this](bool result, const std::string& message) {
        if (result)
        {
            CDialogEx::OnOK();
        }
        else
        {
            CString strMsg;
            strMsg.Format(_T("Failed: \n%hs"), message.c_str());
            AfxMessageBox(strMsg);
        }
    });

    m_okButton.Initialize(IDOK,
                          this,
                          [this]() { OnBnClickedOk(); },
                          PrinterHub::App::ButtonStyle::Success,
                          _T("OK"));
    int selectedStatus = 0;
    int brandIndex = 0;
    if (m_controller->IsEditing())
    {
        SetupForEditing();
        brandIndex = m_controller->GetBrandIndex();
        selectedStatus = m_controller->GetStatusIndex();
    }
    serivce.FillComboBox(m_brandComboBox, m_controller->GetBrands(), brandIndex);
    serivce.FillComboBox(m_status, m_controller->GetStatuses(), selectedStatus);

    return TRUE;
}

BEGIN_MESSAGE_MAP(AddPrinterDialog, CDialogEx)
    //ON_BN_CLICKED(IDOK, &AddPrinterDialog::OnBnClickedOk)
    ON_BN_CLICKED(IDCANCEL, &AddPrinterDialog::OnBnClickedCancel)
END_MESSAGE_MAP()


// AddPrinterDialog message handlers

std::string AddPrinterDialog::GetSelectedComboBox(const CComboBox& comboBox) const
{
    CString result;
    comboBox.GetWindowTextW(result);
    return PrinterHub::App::Common::ToStdString(result);
}

void AddPrinterDialog::OnBnClickedOk()
{
    UpdateData(TRUE);
    std::string brand = GetSelectedComboBox(m_brandComboBox);
    std::string status = GetSelectedComboBox(m_status);

    if (!m_controller->SavePrinter(m_model, m_nQuantity, brand, status))
    {
        AfxMessageBox(_T("Invalid printer information."));
        return;
    }
}

void AddPrinterDialog::OnBnClickedCancel()
{
    //this->CloseWindow();
    CDialogEx::OnCancel();
}
