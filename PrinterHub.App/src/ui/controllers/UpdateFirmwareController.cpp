#include "pch.h"
#include "UpdateFirmwareController.h"
#include "core/PrinterHubContext.h"
#include "domain/Printer/Printer.h"
#include "domain/Firmware/FirmwarePackage.h"
#include "Common/Common.h"

namespace PrinterHub::App
{
    UpdateFirmwareController::UpdateFirmwareController(PrinterHub::Core::PrinterHubContext& context,
                                                       int selectedPrinterIndex)
        : m_context(context), m_selectedPrinterIndex(selectedPrinterIndex)
    {
        m_printer = m_context.printer_manager()->GetAt(selectedPrinterIndex);
        if (m_printer)
        {
            m_firmwareByBrand = m_context.firmware_manager()->getFirmwareByBrand(m_printer->GetBrand());
            m_firmwareHistory = m_context.firmware_manager()->getFirmwareByHistory(
                m_printer->getFirmwareHistoryVector());
        }
        m_receiver.Listen<PrinterChangedEvent>(this, &UpdateFirmwareController::OnPrinterChanged);
    }

    std::wstring UpdateFirmwareController::GetPrinterModel() const
    {
        return m_printer ? Common::ToCString(m_printer->GetModel()).GetString() : L"";
    }

    std::wstring UpdateFirmwareController::GetPrinterBrand() const
    {
        return m_printer ? Common::ToCString(m_printer->GetBrand()).GetString() : L"";
    }

    bool UpdateFirmwareController::IsPrinterInService() const
    {
        return m_printer ? (m_printer->GetStatus() == PrinterHub::Core::Status::IN_SERVICE) : false;
    }

    std::vector<std::wstring> UpdateFirmwareController::GetFirmwareNamesByBrand() const
    {
        std::vector<std::wstring> names;
        for (const auto& fw : m_firmwareByBrand)
        {
            names.push_back(Common::ToCString(fw->getName()).GetString());
        }
        return names;
    }

    std::wstring UpdateFirmwareController::GetFirmwareVersionAt(int index) const
    {
        if (index >= 0 && index < static_cast<int>(m_firmwareByBrand.size()))
        {
            return Common::ToCString(m_firmwareByBrand[index]->getVersion()).GetString();
        }
        return L"";
    }

    int UpdateFirmwareController::GetHistoryCount() const
    {
        return static_cast<int>(m_firmwareHistory.size());
    }

    FirmwareVM UpdateFirmwareController::GetHistoryItemAt(int index)
    {
        if (index >= 0 && index < static_cast<int>(m_firmwareHistory.size()))
        {
            return FirmwareVM(*m_firmwareHistory[index]);
        }
        return FirmwareVM();
    }

    void UpdateFirmwareController::SetOnPrinterChangedCallback(std::function<void()> callback)
    {
        m_onPrinterChangedCallback = callback;
    }

    bool UpdateFirmwareController::UpgradeFirmware(int selectedFirmwareIndex)
    {
        if (!m_printer || selectedFirmwareIndex < 0 || selectedFirmwareIndex >= static_cast<int>(m_firmwareByBrand.
            size()))
        {
            return false;
        }
        std::string printerId = m_printer->GetId();
        const auto firmware = m_firmwareByBrand[selectedFirmwareIndex];
        m_context.firmware_queue().enqueueUpgrade(printerId, firmware->GetId());
        return true;
    }

    void UpdateFirmwareController::ReloadHistory()
    {
        if (m_printer)
        {
            m_firmwareHistory.clear();
            m_firmwareHistory = m_context.firmware_manager()->getFirmwareByHistory(
                m_printer->getFirmwareHistoryVector());
        }
    }

    void UpdateFirmwareController::OnPrinterChanged(const PrinterChangedEvent& evt)
    {
        if (!evt.result) return;
        ReloadHistory();
        if (m_onPrinterChangedCallback)
        {
            m_onPrinterChangedCallback();
        }
    }
}
