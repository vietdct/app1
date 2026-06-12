#include "pch.h"
#include "ImportFileCommand.h"

#include "Common/Common.h"
#include "Logic/Serializer/PrinterDataSerializer.h"
#include "Logic/Service/SnapshotService.h"

PrinterHub::App::ImportFileCommand::ImportFileCommand(FileType fileType, const std::shared_ptr<Core::PrinterHubContext>& context)
    : m_fileType(fileType), m_context(context)
{
}

CString PrinterHub::App::ImportFileCommand::OpenFilePicker(FileType import_file) const
{
    CString filter = _T("All Files (*.*)|*.*||");
    switch (import_file) {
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
    TRUE,               // TRUE = Open, FALSE = Save
    nullptr,
    nullptr,
    OFN_FILEMUSTEXIST | OFN_HIDEREADONLY,
    filter);

    if (dlg.DoModal() == IDOK)
    {
        CString filePath = dlg.GetPathName();
        return filePath;
    }
    return CString();
}

void PrinterHub::App::ImportFileCommand::ImportBinaryFileDB(const CString& filePath)
{
    SnapshotService snapService;
    snapService.Load(filePath, m_context);
}

void PrinterHub::App::ImportFileCommand::Execute()
{
    CString filePath = OpenFilePicker(m_fileType);
    if (filePath.IsEmpty())
    {
        return;
    }
    LOG_INFO("Selected file for import:" << Common::ToStdString(filePath));
    switch (m_fileType) {
    case FileType::CSV:
            m_context->ImportPrinter(Common::ToStdString(filePath));
            break;
        case FileType::TXT:
            // Handle TXT file import
            m_context->ImportFirmwareHistory(Common::ToStdString(filePath));
            break;
        case FileType::BIN:
            // Handle BIN file import
            ImportBinaryFileDB(filePath);
            break;
    }
}
