#pragma once
#include "core_pch.h"
#include "domain/Firmware/FirmwarePackage.h"

namespace PrinterHub::Core
{
    class FirmwareCatalog
    {
    private:
        static FirmwareCatalog* instance_;
        static std::once_flag onceFlag_;

        FirmwareCatalog() = default;
        
    public :
        FirmwareCatalog(const FirmwareCatalog&) = delete;
        FirmwareCatalog& operator=(const FirmwareCatalog&) = delete;
        static FirmwareCatalog& GetInstance();
        ~FirmwareCatalog();
        
        void RegisterFirmware(std::string& name, std::string& version, size_t sizeByte, BrandName compatibleBrand);
        FirmwarePackage GetFirmware(const std::string& id);
    };
}
