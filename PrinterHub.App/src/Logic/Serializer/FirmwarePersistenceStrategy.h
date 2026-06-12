#pragma once
#include "IPersistenceStrategy.h"

namespace PrinterHub::App
{
    class FirmwarePersistenceStrategy : public IPersistenceStrategy
    {
    public :
        FirmwarePersistenceStrategy();
        void Save(CArchive& ar, const std::shared_ptr<Core::PrinterHubContext>& ctx) override;
        void Load(CArchive& ar, const std::shared_ptr<Core::PrinterHubContext>& ctx, const int& dataVersion) override;
        CString GetName() const override;
        bool IsAvailable(const int& currentDataVer) const override;
    };
}
