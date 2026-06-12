#include "pch.h"
#include "OpenFirmwareHistoryCommand.h"

#include "FirmwareScreen.h"

PrinterHub::App::OpenFirmwareHistoryCommand::OpenFirmwareHistoryCommand(const std::shared_ptr<Core::PrinterHubContext>& context)
    : m_context(context)
{
}

void PrinterHub::App::OpenFirmwareHistoryCommand::Execute()
{
    FirmwareScreen firmwareScreen(*m_context);
    firmwareScreen.DoModal();
}
