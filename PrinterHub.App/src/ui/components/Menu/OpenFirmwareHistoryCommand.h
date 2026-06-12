#pragma once
#include "IMenuCommand.h"
#include "core/PrinterHubContext.h"

namespace PrinterHub::App
{
    class OpenFirmwareHistoryCommand : public IMenuCommand
    {
        std::shared_ptr<Core::PrinterHubContext> m_context;
    public:
        OpenFirmwareHistoryCommand(const std::shared_ptr<Core::PrinterHubContext>& context);
        void Execute() override;
    };
}
