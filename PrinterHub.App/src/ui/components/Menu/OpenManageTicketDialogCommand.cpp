#include "pch.h"
#include "OpenManageTicketDialogCommand.h"
#include <TicketScreen.h>


PrinterHub::App::OpenManageTicketDialogCommand::OpenManageTicketDialogCommand(const std::shared_ptr<Core::PrinterHubContext>& context)
    : m_context(context)
{
}

void PrinterHub::App::OpenManageTicketDialogCommand::Execute()
{
    TicketScreen ticketScreen(*m_context);
    ticketScreen.DoModal();
}
