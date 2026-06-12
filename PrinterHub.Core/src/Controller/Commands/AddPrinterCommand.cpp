#include "AddPrinterCommand.h"

#include "Controller/EventWrappers/DefinedEvent.h"
#include "core/EventBus.h"
using namespace PrinterHub::Core;

void AddPrinterCommand::Execute()
{
    if (m_printerManager.lock()->Add(m_printer))
    {
        PrinterChangedEvent payload{true , m_printer->GetId(), ""};
        EventBus::Get().Publish(payload);
    }
    else
    {
        PrinterChangedEvent payload{false, "create printer fail"};
        EventBus::Get().Publish(payload);
    }
}

void AddPrinterCommand::Undo()
{
    m_printerManager.lock()->RemovePrinter(m_printer->GetId());
    EventBus::Get().Publish<PrinterManagerHasApplyChanged>();
}
