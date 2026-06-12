#pragma once
#include <string>

#include "core/ICommandBase.h"
#include "domain/Enum/Brand.h"
#include "domain/Printer/Printer.h"

namespace PrinterHub::Core
{
    struct PrinterUpdateInformation
    {
        std::string modelName;
        BrandName brandName;
        int warrantyPeriod;
        Status pStatus;
    };
    
    class UpdatePrinterCommand : public IUndoableCommand
    {
    private:
        PrinterUpdateInformation m_oldInfo;
        PrinterUpdateInformation m_newInfo;
        std::shared_ptr<Printer> m_printer;
    public:
        UpdatePrinterCommand(const std::shared_ptr<Printer>& printer, const PrinterUpdateInformation&& newInfo);
        void Execute() override;
        void Undo() override;
    };
}
