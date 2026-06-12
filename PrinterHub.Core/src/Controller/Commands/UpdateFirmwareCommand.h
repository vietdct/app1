#pragma once

#include "core/ICommandBase.h"

namespace PrinterHub::Core
{
    class UpdateFirmwareCommand : public IUndoableCommand
    {
        private:
        
    public:
        void Execute() override;
        void Undo() override;
    };
}
