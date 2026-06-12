#include "DeletePrinterCommand.h"
using namespace PrinterHub::Core;
void DeletePrinterCommand::Execute()
{
    if (m_printerManager->SoftDeletePrinter(m_printerId))
    {
        std::cout << "Deleted printer with ID: " << m_printerId << "\n";
    }
    else
    {
        std::cout << "Failed to delete printer with ID: " << m_printerId << "\n";
    }
}

void DeletePrinterCommand::Undo()
{
    auto printer = m_printerManager->GetPrinterById(m_printerId);
    if (printer != nullptr)
    {
        printer->UpdateStatus(m_oldStatus);
        std::cout << "Restored printer with ID: " << m_printerId << "\n";
    }
     else
    {
        std::cout << "Failed to restore printer with ID: " << m_printerId << "\n";
    }
}
