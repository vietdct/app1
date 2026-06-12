#pragma once
#include <memory>
#include <vector>
#include <set>
#include <string>
#include <functional>
#include "core/EventBus.h"
#include "Controller/EventWrappers/DefinedEvent.h"

namespace PrinterHub::Core
{
    class PrinterHubContext;
    class Printer;
}

namespace PrinterHub::App
{
    class AddPrinterController
    {
    public:
        AddPrinterController(PrinterHub::Core::PrinterHubContext& context,
                             std::shared_ptr<PrinterHub::Core::Printer> printer = nullptr);

        bool IsEditing() const;
        std::string GetModel() const;
        int GetWarranty() const;
        int GetBrandIndex() const;
        int GetStatusIndex() const;

        std::vector<std::string> GetBrands() const;
        std::vector<std::string> GetStatuses() const;

        bool SavePrinter(const CString& model, int warrantyMonth, const std::string& brand,
                         const std::string& statusStr);

        void SetOnPrinterChangedCallback(std::function<void(bool result, const std::string& message)> callback);

    private:
        void OnPrinterChanged(const PrinterChangedEvent& evt);

        PrinterHub::Core::PrinterHubContext& m_context;
        std::shared_ptr<PrinterHub::Core::Printer> m_printer;
        EventBus::Receiver m_receiver;
        std::function<void(bool result, const std::string& message)> m_onPrinterChangedCallback;
    };
}
