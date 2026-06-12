#pragma once
#include "core_pch.h"
#include "core/Repository.h"
#include "domain/Firmware/FirmwarePackage.h"
#include <domain/Firmware/UpgradeTask.h>

namespace PrinterHub::Core
{
    class PrinterManager;
    class FirmwareManager;
    class FirmwareQueue
    {
    private:
        std::queue<UpgradeTask> m_upgradeQueue;
        std::weak_ptr<PrinterManager> m_printerManager;
        std::weak_ptr<FirmwareManager> m_firmwareManager;
        std::mutex m_mutex;
        bool m_isProcessing;
    public:
        FirmwareQueue(const std::shared_ptr<PrinterManager>& printerMng,
                      const std::shared_ptr<FirmwareManager>& firmware_manager);
        void enqueueUpgrade(const std::string& printerId, const std::string& firmware);
		void processQueue();
        UpgradeTask DequeueTask();
        size_t NumberOfTask();
    };
}
