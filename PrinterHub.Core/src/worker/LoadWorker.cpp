#include "LoadWorker.h"

#include "Controller/Business/PrinterService.h"
#include "Controller/EventWrappers/DefinedEvent.h"
#include "domain/Printer/Printer.h"
#include "io/FirmwareLog.h"
#include "io/PrinterFormatter.h"
#include "io/PrinterParser.h"
using namespace PrinterHub::Core;

void LoadWorker::DoWork(const std::function<void()>& onFinish) const
{
    CoreConfig app_config = CoreConfig::GetInstance();
    std::vector<std::shared_ptr<Printer>> printers;
    std::vector<std::shared_ptr<FirmwarePackage>> firmwares;
    std::unordered_map<std::string, std::vector<std::shared_ptr<FirmwarePackage>>> printerMap;

    AsyncTask::RunAsyncAndWait(
        [&]()
        {
            printers = FileReader::LoadAsVector<Printer>(app_config.GetPrinterListPath(),
                                                         std::make_shared<PrinterParser>());
            firmwares = FileReader::LoadAsVector<FirmwarePackage>(app_config.GetFirmwareLogPath(),
                std::make_shared<FirmwarePackageParser>());
        },
        [&]()
        {
            printerMap = FileReader::LoadAsMap<FirmwarePackage>(app_config.GetFirmwareLogPath(),
                                                                std::make_shared<FirmwarePackageParser>());
        }
    );

    m_printerManager->ReplaceAll(std::move(printers));
    m_firmwareManager->ReplaceAll(std::move(firmwares));
    PrinterService service;
    service.PopulateFirmwareLogs(m_printerManager, printerMap);
    if (onFinish != nullptr) onFinish();
}

void LoadWorker::LoadPrinters(const std::string& path, const std::shared_ptr<PrinterManager>& printerManager) const
{
    std::vector<std::shared_ptr<Printer>> printers;
    AsyncTask::RunAsyncAndWait(
        [&]()
        {
            printers = FileReader::LoadAsVector<Printer>(path,
                                                         std::make_shared<PrinterParser>());
        }
    );
    printerManager->ReplaceAll(std::move(printers));
}

void LoadWorker::LoadFirmware(const std::string& path, const std::shared_ptr<FirmwareManager>& firmwareManager) const
{
    std::vector<std::shared_ptr<FirmwarePackage>> firmwares;
    AsyncTask::RunAsyncAndWait(
        [&]()
        {
            firmwares = FileReader::LoadAsVector<FirmwarePackage>(path,
                std::make_shared<FirmwarePackageParser>());
        }
    );
    firmwareManager->ReplaceAll(std::move(firmwares));   
}
