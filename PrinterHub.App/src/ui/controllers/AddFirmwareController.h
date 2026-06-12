#pragma once
#include <vector>
#include <string>

namespace PrinterHub::Core
{
    class PrinterHubContext;
}

namespace PrinterHub::App
{
    class AddFirmwareController
    {
    public:
        AddFirmwareController(PrinterHub::Core::PrinterHubContext& context);

        std::vector<std::string> GetBrands() const;
        std::string GetBrandAt(int index) const;

        bool AddFirmware(const CString& name, const CString& version, const CString& sizeBytes, int selectedBrandIndex);

    private:
        PrinterHub::Core::PrinterHubContext& m_context;
    };
}
