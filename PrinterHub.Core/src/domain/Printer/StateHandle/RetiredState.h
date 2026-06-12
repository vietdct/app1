#pragma once
#include "IPrinterStateState.h"

namespace PrinterHub::Core
{
    class RetiredState : public IPrinterStateState
    {
    public:
        bool HandleTransition() override;
    };
}
