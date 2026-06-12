#pragma once

namespace PrinterHub::Core
{
    class IPrinterStateState
    {
    public:
        virtual ~IPrinterStateState() = default;
        virtual bool HandleTransition() = 0;
    };
}
