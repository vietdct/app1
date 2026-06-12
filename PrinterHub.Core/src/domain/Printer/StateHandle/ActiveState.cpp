#include "ActiveState.h"

PrinterHub::Core::ActiveState::ActiveState(Printer* printer)
    : m_printer(*printer)
{
    m_printer.UpdateStatus(Status::ACTIVE);
}

bool PrinterHub::Core::ActiveState::HandleTransition()
{
    return true;
}
