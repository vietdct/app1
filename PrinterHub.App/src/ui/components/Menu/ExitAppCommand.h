#pragma once
#include "IMenuCommand.h"

namespace PrinterHub::App
{
    class ExitAppCommand : public IMenuCommand
    {
    public
    :
        void Execute() override;
    };
}
