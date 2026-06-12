#pragma once
#include "PrinterManager.h"

namespace PrinterHub::Core
{
    class PrinterService
    {
    public :
        void PopulateFirmwareLogs(const std::shared_ptr<PrinterManager>& printerManager, std::unordered_map<std::string, std::vector<std::shared_ptr<FirmwarePackage>>>& firmwareHistory) const;
    };
}
