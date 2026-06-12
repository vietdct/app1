#pragma once
#include "IPersistenceStrategy.h"

namespace PrinterHub::App
{
    class PrinterPersistenceStrategy : public IPersistenceStrategy
    {
    
    public:
        PrinterPersistenceStrategy();

        void Save(CArchive& ar, const std::shared_ptr<Core::PrinterHubContext>& ctx) override;
        std::vector<std::string> ConvertHistory(const CString& history) const;
        void Load(CArchive& ar, const std::shared_ptr<Core::PrinterHubContext>& ctx, const int& dataVersion) override;
        CString GetName() const override;
        bool IsAvailable(const int& currentDataVer) const override;
    };
}
