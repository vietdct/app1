#include "InServiceState.h"

#include "ActiveState.h"
#include "core/CoreConfig.h"

PrinterHub::Core::InServiceState::InServiceState(Printer* printer)
    : m_printer(*printer)
{
    m_printer.UpdateStatus(Status::IN_SERVICE);
    m_start = std::time(nullptr);
    m_end = m_start + CoreConfig::GetInstance().DelayTime();
}

bool PrinterHub::Core::InServiceState::HandleTransition()
{
    time_t now = std::time(nullptr);
    if (now >= m_end && m_printer.GetStatus() == Status::IN_SERVICE)
    {
        m_printer.SetState(new ActiveState(&m_printer));
        return true;
    }
    return false;
}
