#include "AddFirmwareCommand.h"

#include "Controller/EventWrappers/DefinedEvent.h"
#include "core/EventBus.h"
using namespace PrinterHub::Core;

void AddFirmwareCommand::Execute()
{
    if (m_firmwareManager.lock()->Add(m_firmware))
    {
        EventBus::Get().Publish<OnFirmwareAddedEvent>();
    }
}

void AddFirmwareCommand::Undo()
{
    m_firmwareManager.lock()->RemoveFirmware(m_firmware->GetId());
}
