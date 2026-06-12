#pragma once
#include "core/PrinterHubContext.h"

namespace PrinterHub::App
{
    class IPersistenceStrategy {
    public:
        virtual ~IPersistenceStrategy() = default;
    
        virtual void Save(CArchive& ar, const std::shared_ptr<Core::PrinterHubContext>& ctx) = 0;
        virtual void Load(CArchive& ar, const std::shared_ptr<Core::PrinterHubContext>& ctx , const int& dataVersion) = 0;
        
        virtual CString GetName() const = 0; 
        virtual bool IsAvailable(const int& currentDataVer) const = 0;
    };
}
