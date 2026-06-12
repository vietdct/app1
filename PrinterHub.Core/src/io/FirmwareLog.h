#pragma once
#include "IFileFormatter.h"
#include "core/CoreConfig.h"
#include "core/EventBus.h"
#include "Controller/Business/PrinterManager.h"

namespace PrinterHub::Core
{
    class FirmwareLog
    {
        EventBus::Receiver m_receiver;
        PrinterManager m_printerManager;
        CoreConfig& m_appConfig;

    public:
        FirmwareLog() : m_appConfig(CoreConfig::GetInstance()){}
        FirmwareLog(const PrinterManager &printerManager);
        void Log(const FirmwarePackage& package) const;
        void Load();
    };

    class FirmwareLogFormatter : public IFileFormatter<FirmwarePackage>
    {
    public:
        std::string Format(const FirmwarePackage& obj) const override;
    };
    
    class FirmwarePackageParser : public IFileParser<FirmwarePackage>
    {
    public:
        std::pair<std::string, std::shared_ptr<FirmwarePackage>> Parse(const std::string& line) override;
        bool HasHeader() override { return false; }

    protected:
        std::vector<std::string> Split(const std::string& line) override;
    };
}
