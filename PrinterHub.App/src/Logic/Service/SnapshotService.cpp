#include "pch.h"
#include "SnapshotService.h"

#include "Logic/Serializer/PrinterDataSerializer.h"

void PrinterHub::App::SnapshotService::Load(const CString& filePath,
                                            std::shared_ptr<PrinterHub::Core::PrinterHubContext>& ctx) const
{
    Core::AsyncTask::Run([this , ctx , filePath]()
    {
        CFile file(filePath, CFile::modeRead);
        ASSERT(file.m_hFile != CFile::hFileNull);
        CArchive ar(&file, CArchive::load);
        int dataVersion;
        if (file.GetLength() == 0)
        {
            dataVersion = 0;
        }
        else
        {
            ar >> dataVersion;
        }
        PrinterHubSerializer serializer(ctx, dataVersion);
        try
        {
            serializer.Serialize(ar);
        }
        catch (const std::exception& e)
        {
            LOG_INFO("Failed to load printer data: " << e.what());
        }
        ar.Close();
        file.Close();
    });
}

void PrinterHub::App::SnapshotService::Save(const CString& filePath, const
                                            std::shared_ptr<Core::PrinterHubContext>& ctx) const
{
    Core::AsyncTask::Run([this , filePath, ctx]()
    {
        InternalSave(filePath, ctx);
    });
}

void PrinterHub::App::SnapshotService::AutoSave(const std::shared_ptr<PrinterHub::Core::PrinterHubContext>& ctx) const
{
    Core::AsyncTask::RunAsyncAndWait([this, ctx]()
    {
        InternalSave(_T("System_data.bin"), ctx);
    });
}

void PrinterHub::App::SnapshotService::InternalSave(const CString& filePath,
                                                    const std::shared_ptr<Core::PrinterHubContext>& ctx) const
{
    CFile file(filePath, CFile::modeCreate | CFile::modeWrite);
    ASSERT(file.m_hFile != CFile::hFileNull);
    CArchive ar(&file, CArchive::store);
    PrinterHubSerializer serializer(ctx, DATA_VERSION);
    serializer.Serialize(ar);
    ar.Close();
    file.Close();
}
