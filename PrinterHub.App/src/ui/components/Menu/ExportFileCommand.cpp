#include "pch.h"
#include "ExportFileCommand.h"

#include "Common/Common.h"
#include "Logic/Service/SnapshotService.h"

PrinterHub::App::ExportFileCommand::ExportFileCommand(FileType fileType, const std::shared_ptr<Core::PrinterHubContext>& context)
    : m_ctx(context), m_fileType(fileType)
{
}

CString PrinterHub::App::ExportFileCommand::GetFileExportFileName()
{
    CString filter = _T("All Files (*.*)|*.*||");
    switch (m_fileType) {
    case FileType::CSV:
        filter = _T("CSV Files (*.csv)|*.csv||");
        break;
    case FileType::TXT:
        filter = _T("Text Files (*.txt)|*.txt||");
        break;
    case FileType::BIN:
        filter = _T("Binary Files (*.bin)|*.bin||");
        break;
    }

    CFileDialog dlg(
    FALSE,               // TRUE = Open, FALSE = Save
    nullptr,
    nullptr,
    OFN_FILEMUSTEXIST | OFN_HIDEREADONLY,
    filter);
    if (dlg.DoModal() == IDOK)
    {
        CString filePath = dlg.GetPathName();
        
        if (PathFindExtension(filePath) == nullptr || _tcslen(PathFindExtension(filePath)) == 0)
        {
            switch (m_fileType) {
            case FileType::CSV:
                filePath += _T(".csv");
                break;
            case FileType::TXT:
                filePath += _T(".txt");
                break;
            case FileType::BIN:
                filePath += _T(".bin");
                break;
            }
        }
        return filePath;
    }
    return CString();   
}

void PrinterHub::App::ExportFileCommand::Execute()
{
    CString outFilePath = GetFileExportFileName();
    if (outFilePath.IsEmpty())
    {
        return;
    }
    LOG_INFO("Selected file for export:" << Common::ToStdString(outFilePath));
    switch (m_fileType) {
    case FileType::CSV:
        m_ctx->ExportPrinter(Common::ToStdString(outFilePath));
        break;
    case FileType::TXT:
        // Handle TXT file export
        m_ctx->ExportFirmwareHistory(Common::ToStdString(outFilePath));
        break;
    case FileType::BIN:
        // Handle BIN file export
        SnapshotService snapService;
        snapService.Save(outFilePath, m_ctx);
        break;
    }
}
