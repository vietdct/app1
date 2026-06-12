#pragma once
#include "IMenuCommand.h"
#include "core/PrinterHubContext.h"

namespace PrinterHub::App
{
    enum class FileType { CSV, TXT , BIN };
    class ImportFileCommand : public IMenuCommand
    {
        FileType m_fileType;
        std::shared_ptr<Core::PrinterHubContext> m_context;
    public:
        ImportFileCommand(FileType fileType, const std::shared_ptr<Core::PrinterHubContext>& context);
        CString OpenFilePicker(FileType import_file) const;
        void ImportBinaryFileDB(const CString& filePath);
        void Execute() override;
    };
}
