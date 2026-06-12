#pragma once
#include "IMenuCommand.h"
#include "core/PrinterHubContext.h"

namespace PrinterHub::App
{
    class OpenManageTicketDialogCommand : public IMenuCommand
    {
        std::shared_ptr<Core::PrinterHubContext> m_context;
    public:
        OpenManageTicketDialogCommand(const std::shared_ptr<Core::PrinterHubContext>& context);
        void Execute() override;
    };
}
