#pragma once
#include <memory>
#include <vector>
#include <string>
#include <functional>
#include "core/EventBus.h"
#include "Controller/EventWrappers/DefinedEvent.h"
#include "ViewModel/FirmwareVM.h"

namespace PrinterHub::Core
{
    class PrinterHubContext;
    class Printer;
    class FirmwarePackage;
}

namespace PrinterHub::App
{
    class UpdateFirmwareController
    {
    public:
        UpdateFirmwareController(PrinterHub::Core::PrinterHubContext& context, int selectedPrinterIndex);

        std::wstring GetPrinterModel() const;
        std::wstring GetPrinterBrand() const;
        bool IsPrinterInService() const;

        std::vector<std::wstring> GetFirmwareNamesByBrand() const;
        std::wstring GetFirmwareVersionAt(int index) const;

        int GetHistoryCount() const;
        FirmwareVM GetHistoryItemAt(int index);

        void SetOnPrinterChangedCallback(std::function<void()> callback);

        bool UpgradeFirmware(int selectedFirmwareIndex);

    private:
        void OnPrinterChanged(const PrinterChangedEvent& evt);
        void ReloadHistory();

        PrinterHub::Core::PrinterHubContext& m_context;
        std::shared_ptr<PrinterHub::Core::Printer> m_printer;
        int m_selectedPrinterIndex;
        std::vector<std::shared_ptr<PrinterHub::Core::FirmwarePackage>> m_firmwareByBrand;
        std::vector<std::shared_ptr<PrinterHub::Core::FirmwarePackage>> m_firmwareHistory;

        EventBus::Receiver m_receiver;
        std::function<void()> m_onPrinterChangedCallback;
    };
}
