#pragma once
#include "ImportFileCommand.h"
#include "core/PrinterHubContext.h"

namespace PrinterHub::App
{
    class ExportFileCommand : public IMenuCommand
    {
    private:
        std::shared_ptr<Core::PrinterHubContext> m_ctx;
        FileType m_fileType;
    public:
        ExportFileCommand(FileType fileType, const std::shared_ptr<Core::PrinterHubContext>& context);
        CString GetFileExportFileName();
        void Execute() override;
    };
}
