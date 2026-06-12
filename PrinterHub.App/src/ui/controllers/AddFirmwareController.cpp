#include "pch.h"
#include "AddFirmwareController.h"

#include "ui/Validators/FirmwareValidator.h"
#include "Common/Common.h"
#include "core/PrinterHubContext.h"
#include "Controller/Commands/AddFirmwareCommand.h"

namespace PrinterHub::App
{
    AddFirmwareController::AddFirmwareController(PrinterHub::Core::PrinterHubContext& context)
        : m_context(context)
    {
    }

    std::vector<std::string> AddFirmwareController::GetBrands() const
    {
        std::vector<std::string> brands;
        for (const auto& brand : m_context.brand_manager().GetBrands())
        {
            brands.push_back(brand);
        }
        return brands;
    }

    std::string AddFirmwareController::GetBrandAt(int index) const
    {
        if (index >= 0 && index < static_cast<int>(m_context.brand_manager().GetBrands().size()))
        {
            return m_context.brand_manager()[index];
        }
        return EMPTY_STR;
    }

    bool AddFirmwareController::AddFirmware(const CString& name, const CString& version, const CString& sizeBytes,
                                            int selectedBrandIndex)
    {
        FirmwareValidator validator;
        if (!validator.ValidateFirmware(name, version, sizeBytes))
        {
            return false;
        }

        std::string nameStd = Common::ToStdString(name);
        std::string versionStd = Common::ToStdString(version);
        std::string sizeBytesStd = Common::ToStdString(sizeBytes);
        size_t sizebyte_n = static_cast<size_t>(std::stoull(sizeBytesStd));

        std::string brand = GetBrandAt(selectedBrandIndex);

        auto firmware = PrinterHub::Core::FirmwarePackage::Create(
            nameStd,
            versionStd,
            sizebyte_n,
            brand
        );

        auto cmd = std::make_shared<PrinterHub::Core::AddFirmwareCommand>(firmware, m_context.firmware_manager());
        m_context.undo_redo_manager().Execute(cmd);
        return true;
    }
}
