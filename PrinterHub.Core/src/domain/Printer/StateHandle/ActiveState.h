#pragma once
#include "InServiceState.h"
#include "IPrinterStateState.h"

namespace PrinterHub::Core
{
    class ActiveState : public IPrinterStateState
    {
        Printer& m_printer;
    public:
        bool HandleTransition() override;
        explicit ActiveState(Printer* printer);
    };
}
