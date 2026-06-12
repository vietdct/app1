#pragma once
#include "core/ICommandBase.h"

namespace PrinterHub::App
{
    class IMenuCommand : public ICommandBase
    {
    public:
        virtual ~IMenuCommand() override = default;
    };
}
