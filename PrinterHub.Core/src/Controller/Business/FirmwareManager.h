#pragma once
#include "domain/Firmware/FirmwarePackage.h"
#include "domain/Firmware/UpgradeTask.h"
#include "core/Repository.h"
#include <unordered_map>
#include <queue>
#include <core/ISortStrategy.h>
namespace PrinterHub::Core
{
    class FirmwareManager
    {
    private:
        std::vector<std::shared_ptr<FirmwarePackage>> m_firmwareFilterCaches; // Cache for quick access
        Repository<std::shared_ptr<FirmwarePackage>> m_firmware;
        mutable std::mutex m_mutex; // For thread safety
        ISortStrategy* m_sortStrategy;
        bool m_isFiltering;
    public:
        FirmwareManager();

        FirmwareManager(const FirmwareManager& other);
        FirmwareManager& operator=(const FirmwareManager& other);

        bool Add(const std::shared_ptr<FirmwarePackage>& printerInfo);
        void RemoveFirmware(const std::string& firmwareId);
        void SaveFirmware(const std::string& path) const;
        const std::vector<std::shared_ptr<FirmwarePackage>>& GetAllFirmware() const;
        std::shared_ptr<FirmwarePackage> GetFirmwareById(const std::string& id) const;
        std::vector<std::shared_ptr<FirmwarePackage>> FilterFirmware(
            std::function<bool(const std::shared_ptr<FirmwarePackage>&)> predicate);
        size_t GetFirmwareCount() const;
        std::shared_ptr<FirmwarePackage> GetAt(size_t index) const;
        bool SoftDeleteFirmware(const std::string& id) const;

        void ReplaceAll(std::vector<std::shared_ptr<FirmwarePackage>>&& vector);
        const std::vector<std::shared_ptr<FirmwarePackage>>& GetCache() const;
        void CancelFiltering();
        bool IsFiltering() const { return m_isFiltering; }
        std::vector<std::shared_ptr<FirmwarePackage>> getFirmwareByBrand(BrandName brand);
		std::vector<std::shared_ptr<FirmwarePackage>> getFirmwareByHistory(const std::vector<std::string>& historyFirmware);
    };
}
