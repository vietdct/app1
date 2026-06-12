#pragma once
#include "IPrinterStateState.h"
#include "domain/Printer/Printer.h"

namespace PrinterHub::Core
{
    class InServiceState : public IPrinterStateState
    {
    private:
        Printer& m_printer;
        std::time_t m_start;
        std::time_t m_end;
    public:
        bool HandleTransition() override;
        explicit InServiceState(Printer* printer);
    };
}
