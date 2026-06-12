#include "FirmwareManager.h"

#include "Controller/EventWrappers/DefinedEvent.h"
#include "worker/AsyncTask.h"
#include "core/CoreConfig.h"
#include "core/EventBus.h"
#include "io/PrinterParser.h"
#include "io/PrinterFormatter.h"
#include <io/FirmwareLog.h>

using namespace PrinterHub::Core;

FirmwareManager::FirmwareManager()
{
    std::cout << "FirmwareManager created.\n";
    m_isFiltering = false;
}

FirmwareManager::FirmwareManager(const FirmwareManager& other)
    : m_firmware(other.m_firmware),
    m_sortStrategy(other.m_sortStrategy)
{
    m_isFiltering = false;
}

FirmwareManager& FirmwareManager::operator=(const FirmwareManager& other)
{
    if (this == &other) return *this;
    this->m_firmware = other.m_firmware;
    this->m_sortStrategy = other.m_sortStrategy;
    return *this;
}

bool FirmwareManager::Add(const std::shared_ptr<FirmwarePackage>& firmwareInfo)
{   
    std::scoped_lock lock(m_mutex);
    if (firmwareInfo == nullptr)
    {
        return false;
    }
    if (m_firmware.isContainId(firmwareInfo.get()->GetId())) {
        OnFirmwareAddedEvent::status = false;
        return true;
    }
    m_firmware.Add(firmwareInfo);
    return true;
}

void FirmwareManager::RemoveFirmware(const std::string& firmwareId)
{
    std::scoped_lock lock(m_mutex);
    m_firmware.Remove(firmwareId);
}

void FirmwareManager::SaveFirmware(const std::string& path) const
{
    
}

const std::vector<std::shared_ptr<FirmwarePackage>>& FirmwareManager::GetAllFirmware() const
{
    return m_firmware.GetAll();
}

size_t FirmwareManager::GetFirmwareCount() const
{
    return m_firmware.Size();
}

bool FirmwareManager::SoftDeleteFirmware(const std::string& id) const
{
    //auto firmwares = GetFirmwareById(id);
    //if (firmwares == nullptr)
    //{
    //    return false;
    //}
    //firmwares->SoftDelete();
    //SavePrinters();
    return true;
}

void FirmwareManager::ReplaceAll(std::vector<std::shared_ptr<FirmwarePackage>>&& vector)
{
    m_firmware.ReplaceAll(std::move(vector));
    EventBus::Get().Publish<FirmwareManagerHasApplyChanged>();
}

const std::vector<std::shared_ptr<FirmwarePackage>>& PrinterHub::Core::FirmwareManager::GetCache() const
{
    std::scoped_lock lock(m_mutex);
    return m_firmwareFilterCaches;
}

void PrinterHub::Core::FirmwareManager::CancelFiltering()
{
    m_isFiltering = false;
    m_firmwareFilterCaches.clear();
}

std::shared_ptr<FirmwarePackage> FirmwareManager::GetFirmwareById(const std::string& id) const
{
    return m_firmware.FindById(id);
}

std::shared_ptr<FirmwarePackage> FirmwareManager::GetAt(size_t index) const
{
    std::scoped_lock lock(m_mutex);

    if (IsFiltering())
    {
        if (index >= m_firmwareFilterCaches.size())
        {
            return nullptr;
        }
        return m_firmwareFilterCaches[index];
    }
    return m_firmware.GetAt(index);
}

std::vector<std::shared_ptr<FirmwarePackage>> FirmwareManager::FilterFirmware(
    std::function<bool(const std::shared_ptr<FirmwarePackage>&)> predicate)
{
    m_firmwareFilterCaches = std::move(m_firmware.Filter(predicate));
    m_isFiltering = true;
    return m_firmwareFilterCaches;
}

std::vector<std::shared_ptr<FirmwarePackage>> FirmwareManager::getFirmwareByBrand(BrandName brand) 
{
    std::vector<std::shared_ptr<FirmwarePackage>> result;
    for (const auto& package : m_firmware.GetAll())
    {   
        if (package->GetBrand() == brand)
        {
            result.push_back(package);
        }
    }

    return result;
}

std::vector<std::shared_ptr<FirmwarePackage>> FirmwareManager::getFirmwareByHistory(const std::vector<std::string>& historyFirmware)
{
	std::vector<std::shared_ptr<FirmwarePackage>> result;
    for (const auto& history : historyFirmware)
    {
        if (auto package = m_firmware[history])
        {
            result.push_back(package);
        }
        
    }
	
	return result;
}