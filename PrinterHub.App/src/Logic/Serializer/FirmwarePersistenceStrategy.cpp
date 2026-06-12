#include "pch.h"
#include "FirmwarePersistenceStrategy.h"
#include "Common/Common.h"

PrinterHub::App::FirmwarePersistenceStrategy::FirmwarePersistenceStrategy()
{
}

void PrinterHub::App::FirmwarePersistenceStrategy::Save(CArchive& ar,
    const std::shared_ptr<Core::PrinterHubContext>& ctx)
{
    ar << GetName();
    LOG_DEBUG("Writing Firmware Strategy Marker: " << Common::ToStdString(GetName()));

    auto firmwaremng = ctx->firmware_manager();
    size_t count = firmwaremng->GetAllFirmware().size();
    ar << count;
    LOG_DEBUG("Writing Firmware count: " << count);
    
    for (const auto& firmware : firmwaremng->GetAllFirmware())
    {
        std::string id = firmware->GetId();
        std::string name = firmware->getName();
        std::string version = firmware->getVersion();
        size_t size = firmware->getSizeByte();
        std::string brand = firmware->GetBrand();
        
        ar << Common::ToCString(id);
        ar << Common::ToCString(name);
        ar << Common::ToCString(version);
        ar << size;
        ar << Common::ToCString(brand);
        
        LOG_DEBUG("Writing Firmware Package - ID: " << id
                  << ", Name: " << name
                  << ", Version: " << version
                  << ", Size: " << size
                  << ", Brand: " << brand);
    }
}

void PrinterHub::App::FirmwarePersistenceStrategy::Load(CArchive& ar,
    const std::shared_ptr<Core::PrinterHubContext>& ctx, const int& dataVersion)
{
    if (!IsAvailable(dataVersion)) return;
    auto printerMng = ctx->firmware_manager();
    CString marker;
    ar >> marker;
    LOG_DEBUG("Reading Firmware Strategy Marker: " << Common::ToStdString(marker));
    if (marker != GetName())
    {
        throw std::runtime_error("Invalid firmware data file");
    }
    size_t count;
    ar >> count;
    LOG_DEBUG("Reading Firmware count: " << count);

    std::vector<std::shared_ptr<Core::FirmwarePackage>> firmwares;

    for (size_t i = 0; i < count; ++i)
    {
        CString id, name, version, brandStr;
        size_t sizebytes;
        ar >> id;
        ar >> name;
        ar >> version;
        ar >> sizebytes;
        ar >> brandStr;
        
        std::string idStr = std::string(CT2A(id));
        std::string nameStr = std::string(CT2A(name));
        std::string versionStr = std::string(CT2A(version));
        std::string brandNameStr = Common::ToStdString(brandStr);
        
        LOG_DEBUG("Reading Firmware Package - ID: " << idStr
                  << ", Name: " << nameStr
                  << ", Version: " << versionStr
                  << ", Size: " << sizebytes
                  << ", Brand: " << brandNameStr);
        
        auto firmware = Core::FirmwarePackage::Restore(
            idStr,
            nameStr,
            versionStr,
            sizebytes,
            brandNameStr
        );

        firmwares.push_back(firmware);
    }

    printerMng->ReplaceAll(std::move(firmwares));
}

CString PrinterHub::App::FirmwarePersistenceStrategy::GetName() const
{
    return _T("FIRMWARE");
}

bool PrinterHub::App::FirmwarePersistenceStrategy::IsAvailable(const int& currentDataVer) const
{
    return currentDataVer >= 1;   
}
