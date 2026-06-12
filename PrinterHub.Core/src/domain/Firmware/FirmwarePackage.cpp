#include "FirmwarePackage.h"

#include <sstream>

#include "core/define.h"
#include <stdexcept>

using namespace PrinterHub::Core;

FirmwarePackage::FirmwarePackage(const FirmwarePackage& other)
{
    this->m_name = other.m_name;
    this->m_version = other.m_version;
    this->m_sizeByte = other.m_sizeByte;
    this->m_compatibleBrand = other.m_compatibleBrand;
    this->m_firmwareId = other.m_firmwareId;
}

FirmwarePackage& FirmwarePackage::operator=(const FirmwarePackage& other)
{
    this->m_name = other.m_name;
    this->m_version = other.m_version;
    this->m_sizeByte = other.m_sizeByte;
    this->m_compatibleBrand = other.m_compatibleBrand;
    this->m_firmwareId = other.m_firmwareId;
    return *this;
}

FirmwarePackage::FirmwarePackage(FirmwarePackage& other) noexcept
{
    this->m_name = std::move(other.m_name);
    this->m_version = std::move(other.m_version);
    this->m_sizeByte = other.m_sizeByte;
    this->m_compatibleBrand = other.m_compatibleBrand;

    other.m_sizeByte = 0;
    other.m_compatibleBrand = "";
}

FirmwarePackage& FirmwarePackage::operator=(FirmwarePackage&& other) noexcept
{
    this->m_name = std::move(other.m_name);
    this->m_version = std::move(other.m_version);
    this->m_sizeByte = other.m_sizeByte;
    this->m_compatibleBrand = other.m_compatibleBrand;

    other.m_sizeByte = 0;
    other.m_compatibleBrand = "";
    return *this;
}

std::string FirmwarePackage::to_string() const
{
    std::ostringstream oss;
    oss << m_firmwareId << "|" <<
        m_name << "|" <<
        m_version << "|" <<
        m_sizeByte << "|" <<
        m_compatibleBrand;
    return oss.str();
}

std::shared_ptr<FirmwarePackage> FirmwarePackage::Create(const std::string& name, const std::string& version, const std::size_t& size, BrandName brand)
{
    if (name.empty() || version.empty() || size < 0) {
        return nullptr;
    }
    std::string id = "{" + name + "_" + version + "_" + brand + "}";
    return std::make_shared<FirmwarePackage>(
            id, name, version, size , brand
        );
}

std::shared_ptr<FirmwarePackage> FirmwarePackage::Restore(const std::string& id, const std::string& name, const std::string& version, const std::size_t& size, BrandName brand) {
    return std::make_shared<FirmwarePackage>(id, name, version, size, brand);
}