#pragma once
#include <string>

#include "core/ICommandBase.h"
#include "domain/Enum/PrinterStatus.h"
#include "Controller/Business/PrinterManager.h"

namespace PrinterHub::Core
{
    class DeletePrinterCommand :
        public
    IUndoableCommand
    {
        std::string m_printerId;
        Status m_oldStatus;
        std::shared_ptr<PrinterManager> m_printerManager;
    public
    :
        DeletePrinterCommand(const std::string& m_printer_id, const std::shared_ptr<PrinterManager>& m_printer_manager)
            : m_printerId(m_printer_id),
              m_printerManager(m_printer_manager)
        {
            if (auto printer = m_printerManager->GetPrinterById(m_printerId))
            {
                m_oldStatus = printer->GetStatus();
            }
        }

        void Execute() override;
        void Undo() override;
    };
}
