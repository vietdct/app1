#include "UpdatePrinterCommand.h"

PrinterHub::Core::UpdatePrinterCommand::UpdatePrinterCommand(const std::shared_ptr<Printer>& printer,
    const PrinterUpdateInformation&& newInfo)
        : m_newInfo(newInfo), m_printer(printer)
{
    m_oldInfo = {
        .modelName = printer->GetModel(),
        .brandName = printer->GetBrand(),
        .warrantyPeriod = printer->GetWarranty(),
        .pStatus = printer->GetStatus(),
    };
}

void PrinterHub::Core::UpdatePrinterCommand::Execute()
{
    m_printer->UpdateInfo(m_newInfo);
}

void PrinterHub::Core::UpdatePrinterCommand::Undo()
{
    m_printer->UpdateInfo(m_oldInfo);
}
