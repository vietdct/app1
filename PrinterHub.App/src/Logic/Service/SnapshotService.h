#pragma once
#include "core/PrinterHubContext.h"

namespace PrinterHub::App
{
    class SnapshotService
    {
    private:
        const int DATA_VERSION = 1;
        void InternalSave(const CString& filePath, const std::shared_ptr<Core::PrinterHubContext>& ctx) const;
    public :
        void Load(const CString& filePath, std::shared_ptr<PrinterHub::Core::PrinterHubContext>& ctx) const;
        void Save(const CString& filePath, const std::shared_ptr<PrinterHub::Core::PrinterHubContext>& ctx) const;
        void AutoSave(const std::shared_ptr<PrinterHub::Core::PrinterHubContext>& ctx) const;
    };
}
