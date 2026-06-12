#pragma once
#include "core_pch.h"
#include "Controller/Business/PrinterManager.h"
#include "io/IFileParser.h"
#include "io/FileReader.h"
#include "worker/AsyncTask.h"
#include <Controller/Business/FirmwareManager.h>

namespace PrinterHub::Core
{
    class LoadWorker
    {
    private:
        std::shared_ptr<PrinterManager> m_printerManager;
        std::shared_ptr<FirmwareManager> m_firmwareManager;
    public:
        LoadWorker() = default;
        LoadWorker(const std::shared_ptr<PrinterManager>& printerManager, const std::shared_ptr<FirmwareManager>& firmwareManager) 
            : m_printerManager(printerManager), m_firmwareManager(firmwareManager) {}
        void DoWork(const std::function<void()>& onFinish = nullptr) const;
        
        void LoadPrinters(const std::string& path , const std::shared_ptr<PrinterManager>& printerManager) const;
        void LoadFirmware(const std::string& path , const std::shared_ptr<FirmwareManager>& firmwareManager) const;
    };
}
