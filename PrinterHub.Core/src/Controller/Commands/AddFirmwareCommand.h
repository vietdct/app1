#pragma once

#include "core_pch.h"
#include "core/ICommandBase.h"
#include <domain/Firmware/FirmwarePackage.h>
#include <Controller/Business/FirmwareManager.h>

namespace PrinterHub::Core
{
    class AddFirmwareCommand : public IUndoableCommand
    {
    private:
        std::shared_ptr<FirmwarePackage> m_firmware;
        std::weak_ptr<FirmwareManager> m_firmwareManager;
    public:
        AddFirmwareCommand(const std::shared_ptr<FirmwarePackage>& m_firmware, const std::shared_ptr<FirmwareManager>& m_firmwareManager)
            : m_firmware(m_firmware),
            m_firmwareManager(m_firmwareManager)
        {
        }
        void Execute() override;
        void Undo() override;
    };
}
