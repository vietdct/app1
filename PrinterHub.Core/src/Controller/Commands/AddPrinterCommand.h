#pragma once

#include "core_pch.h"
#include "core/ICommandBase.h"
#include "domain/Printer/Printer.h"
#include "Controller/Business/PrinterManager.h"

namespace PrinterHub::Core
{
    class AddPrinterCommand : public IUndoableCommand
    {
    private:
        std::shared_ptr<Printer> m_printer;
        std::weak_ptr<PrinterManager> m_printerManager;
    public:
        AddPrinterCommand(const std::shared_ptr<Printer>& m_printer,const std::shared_ptr<PrinterManager>& m_printer_manager)
            : m_printer(m_printer),
              m_printerManager(m_printer_manager)
        {
        }
        void Execute() override;
        void Undo() override;
    };
}
