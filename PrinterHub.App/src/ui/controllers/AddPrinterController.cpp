#include "pch.h"
#include "AddPrinterController.h"
#include "ui/Validators/PrinterValidator.h"
#include "Common/Common.h"
#include "core/PrinterHubContext.h"
#include "domain/Printer/Printer.h"
#include "domain/Enum/PrinterStatus.h"
#include "Controller/Commands/AddPrinterCommand.h"
#include "Controller/Commands/UpdatePrinterCommand.h"

namespace PrinterHub::App
{
    AddPrinterController::AddPrinterController(PrinterHub::Core::PrinterHubContext& context,
                                               std::shared_ptr<PrinterHub::Core::Printer> printer)
        : m_context(context), m_printer(printer)
    {
        m_receiver.Listen<PrinterChangedEvent>(this, &AddPrinterController::OnPrinterChanged);
    }

    bool AddPrinterController::IsEditing() const
    {
        return m_printer != nullptr;
    }

    std::string AddPrinterController::GetModel() const
    {
        return m_printer ? m_printer->GetModel() : "";
    }

    int AddPrinterController::GetWarranty() const
    {
        return m_printer ? m_printer->GetWarranty() : 12; // default warranty in view is 12
    }

    int AddPrinterController::GetBrandIndex() const
    {
        if (!m_printer) return 0;
        return INDEX_OF(m_context.brand_manager().GetBrands(), m_printer->GetBrand());
    }

    int AddPrinterController::GetStatusIndex() const
    {
        if (!m_printer) return 0;
        return INDEX_OF(PrinterHub::Core::set_printer_status, m_printer->GetStatusString());
    }

    std::vector<std::string> AddPrinterController::GetBrands() const
    {
        std::vector<std::string> brands;
        for (const auto& brand : m_context.brand_manager().GetBrands())
        {
            brands.push_back(brand);
        }
        return brands;
    }

    std::vector<std::string> AddPrinterController::GetStatuses() const
    {
        std::vector<std::string> statuses;
        for (const auto& status : PrinterHub::Core::set_printer_status)
        {
            statuses.push_back(status);
        }
        return statuses;
    }

    bool AddPrinterController::SavePrinter(const CString& model, int warrantyMonth, const std::string& brand,
                                           const std::string& statusStr)
    {
        PrinterValidator validator;
        PrinterHub::Core::Status status = PrinterHub::Core::str_to_status(statusStr);

        if (!validator.ValidatePrinter(model, warrantyMonth, brand, status))
        {
            return false;
        }

        std::string modelStd = Common::ToStdString(model);
        m_context.brand_manager().TryAdd(brand);

        if (m_printer == nullptr)
        {
            auto printer = PrinterHub::Core::Printer::Create(
                modelStd,
                brand,
                warrantyMonth
            );
            auto addCmd = std::make_shared<PrinterHub::Core::AddPrinterCommand>(printer, m_context.printer_manager());
            m_context.undo_redo_manager().Execute(addCmd);
        }
        else
        {
            auto updateCmd = std::make_shared<PrinterHub::Core::UpdatePrinterCommand>(
                m_printer, PrinterHub::Core::PrinterUpdateInformation{
                    .modelName = modelStd,
                    .brandName = brand,
                    .warrantyPeriod = warrantyMonth,
                    .pStatus = status,
                });
            m_context.undo_redo_manager().Execute(updateCmd);
        }

        return true;
    }

    void AddPrinterController::SetOnPrinterChangedCallback(
        std::function<void(bool result, const std::string& message)> callback)
    {
        m_onPrinterChangedCallback = callback;
    }

    void AddPrinterController::OnPrinterChanged(const PrinterChangedEvent& evt)
    {
        if (m_onPrinterChangedCallback)
        {
            m_onPrinterChangedCallback(evt.result, evt.message);
        }
    }
}
