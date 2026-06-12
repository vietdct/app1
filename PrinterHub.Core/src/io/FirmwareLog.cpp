#include "FirmwareLog.h"

#include "FileWriter.h"
#include "core/EventBus.h"
using namespace PrinterHub::Core;

FirmwareLog::FirmwareLog(const PrinterManager &printerManager) 
: m_printerManager(printerManager) , m_appConfig(CoreConfig::GetInstance())
{
    m_receiver.Listen<FirmwarePackage>([this](const FirmwarePackage& package) {
        Log(package);
     });
}

void FirmwareLog::Log(const FirmwarePackage& package) const
{
    bool result = FileWriter<FirmwarePackage>::Save<FirmwarePackage>(m_appConfig.GetFirmwareLogPath(),
        {std::cref(package)}, std::make_shared<FirmwareLogFormatter>(),
        std::ios::app | std::ios::out | std::ios::binary);
}

void FirmwareLog::Load()
{
}

std::string FirmwareLogFormatter::Format(const FirmwarePackage& obj) const
{
    return obj.to_string();
}

std::vector<std::string> FirmwarePackageParser::Split(const std::string& line)
{
    std::vector<std::string> columns;
    std::string_view sv(line); 
    size_t start = 0;
    size_t end = sv.find('|');

    while (end != std::string_view::npos) {
        columns.emplace_back(sv.substr(start, end - start));
        start = end + 1;
        end = sv.find('|', start);
    }
    
    columns.emplace_back(sv.substr(start));
    
    return columns;
}

std::pair<std::string, std::shared_ptr<FirmwarePackage>> FirmwarePackageParser::Parse(
    const std::string& line)
{
    auto columns = Split(line);
    if (columns.size() < 5) 
    {
        return {"", nullptr};
    }
    
    try {
        const std::string& id = columns[0];
        const std::string& name = columns[1];
        const std::string& version = columns[2];
        size_t sizeByte = std::stoul(columns[3]);
        BrandName compatibleBrand = columns[4];
        std::erase(compatibleBrand, '\r');
        std::erase(compatibleBrand, '\n');
        std::erase(compatibleBrand, '\t');
        return { id, std::make_shared<FirmwarePackage>(id, name, version, sizeByte, compatibleBrand)};
    }
    catch (const std::exception& e) {
        throw std::invalid_argument("Invalid firmware package data: " + line + "\n" + e.what());
    }
}


