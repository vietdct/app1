#pragma once
#include "IMenuCommand.h"
#include "core/PrinterHubContext.h"

namespace PrinterHub::App
{
    class OpenNewPrinterDialogCommand : public IMenuCommand
    {
    public:
        OpenNewPrinterDialogCommand(const std::shared_ptr<Core::PrinterHubContext>& ctx);
        void Execute() override;

    private:
        std::shared_ptr<Core::PrinterHubContext> m_ctx;
    };
}
