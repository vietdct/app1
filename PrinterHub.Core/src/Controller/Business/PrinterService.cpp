#include "PrinterService.h"

void PrinterHub::Core::PrinterService::PopulateFirmwareLogs(const std::shared_ptr<PrinterManager>& printerManager,
    std::unordered_map<std::string, std::vector<std::shared_ptr<FirmwarePackage>>>& firmwareHistory) const
{
    const auto allPrinters = printerManager->GetAllPrinters();
    for (const auto& printer : allPrinters)
    {
        auto history = firmwareHistory.find(printer->GetId());
        if (history != firmwareHistory.end())
        {
            printer->PopulateFirmwareLogs(std::move(history->second));
        }
    }
}
