#pragma once

#include <string>

#include "core/define.h"
#include "domain/IBaseEntity.h"
#include "domain/Enum/Brand.h"

namespace PrinterHub::Core
{
    class FirmwarePackage : public IBaseEntity
    {
    private:
        std::string m_firmwareId;
        std::string m_name;
        std::string m_version;
        size_t m_sizeByte;
        BrandName m_compatibleBrand;

    public:
        FirmwarePackage() : m_sizeByte(0) {}

        FirmwarePackage(const std::string& firmwareId, const std::string& name, const std::string& version,
                        size_t size_byte, BrandName compatible_brand)
            : m_firmwareId(firmwareId),
              m_name(name),
              m_version(version),
              m_sizeByte(size_byte),
              m_compatibleBrand(compatible_brand)
        {
            ASSERTION(!firmwareId.empty(), "Printer ID cannot be empty");
            ASSERTION(!name.empty(), "Firmware name cannot be empty");
            ASSERTION(!version.empty(), "Firmware version cannot be empty");
            ASSERTION(size_byte > 0, "Firmware size must be greater than 0");;
        }

        //FirmwarePackage(std::string& name, std::string& version, size_t sizeByte, BrandName compatibleBrand);
        FirmwarePackage(const FirmwarePackage& other);
        FirmwarePackage& operator=(const FirmwarePackage& other);
        FirmwarePackage(FirmwarePackage& other) noexcept;
        FirmwarePackage& operator=(FirmwarePackage&& other) noexcept;
        static std::shared_ptr<FirmwarePackage> Create(const std::string& name, const std::string& version , const std::size_t& size, BrandName brand);
        static std::shared_ptr<FirmwarePackage> Restore(const std::string& id, const std::string& name, const std::string& version, const std::size_t& size, BrandName brand);

        ~FirmwarePackage() = default;
        std::string GetId() const override { return m_firmwareId; }

        std::string to_string() const;

        const std::string& getName() const {
            return m_name;
        }

        const std::string& getVersion() const {
            return m_version;
        }

        size_t getSizeByte() const {
            return m_sizeByte;
        }

        void setPrinterId(const std::string& printerId) {
            m_firmwareId = printerId;
        }

        void setName(const std::string& name) {
            m_name = name;
        }

        void setVersion(const std::string& version) {
            m_version = version;
        }

        void setSizeByte(size_t sizeByte) {
            m_sizeByte = sizeByte;
        }

        BrandName GetBrand() const { 
            return m_compatibleBrand; }
    };
}
