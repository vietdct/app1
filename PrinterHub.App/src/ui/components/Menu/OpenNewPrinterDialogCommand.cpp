#include "pch.h"
#include "OpenNewPrinterDialogCommand.h"

#include "ui/AddPrinterDialog.h"

PrinterHub::App::OpenNewPrinterDialogCommand::OpenNewPrinterDialogCommand(const std::shared_ptr<Core::PrinterHubContext>& ctx)
    : m_ctx(ctx)
{
}

void PrinterHub::App::OpenNewPrinterDialogCommand::Execute()
{
    AddPrinterDialog dlg(*m_ctx, nullptr);
    auto result = dlg.DoModal();
    if (result == IDOK)
    {
        
    }
}
