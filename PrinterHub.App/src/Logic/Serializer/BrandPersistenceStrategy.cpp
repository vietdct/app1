#include "pch.h"
#include "BrandPersistenceStrategy.h"

#include "Common/Common.h"

void PrinterHub::App::BrandPersistenceStrategy::Save(CArchive& ar, const std::shared_ptr<Core::PrinterHubContext>& ctx)
{
    auto brandMng = ctx->brand_manager();
    ar << GetName();
    LOG_DEBUG("Writing Brand Strategy Marker: " << Common::ToStdString(GetName()));
    
    size_t size = brandMng.Size();
    ar << size;
    LOG_DEBUG("Writing Brand count: " << size);
    
    for (const auto& brand : brandMng.GetBrands())
    {
        ar << Common::ToCString(brand);
        LOG_DEBUG("Writing Brand: " << brand);
    }   
}

void PrinterHub::App::BrandPersistenceStrategy::Load(CArchive& ar, const std::shared_ptr<Core::PrinterHubContext>& ctx, const int& dataVersion)
{
    if (!IsAvailable(dataVersion)) return;
    auto& brandMng = ctx->brand_manager();
    CString marker;
    ar >> marker;
    LOG_DEBUG("Reading Brand Strategy Marker: " << Common::ToStdString(marker));
    if (marker != GetName())
    {
        throw std::runtime_error("Invalid brand data file");
    }
    size_t size;
    ar >> size;
    LOG_DEBUG("Reading Brand count: " << size);
    for (size_t i = 0; i < size; i++)
    {
        CString brand;
        ar >> brand;
        std::string brandStd = Common::ToStdString(brand);
        LOG_DEBUG("Reading Brand: " << brandStd);
        brandMng.Add(brandStd);
    }
}

CString PrinterHub::App::BrandPersistenceStrategy::GetName() const
{
    return _T("BRAND");
}

bool PrinterHub::App::BrandPersistenceStrategy::IsAvailable(const int& currentDataVer) const
{
    return currentDataVer >= 2;  
}
