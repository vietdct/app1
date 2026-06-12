#include "pch.h"
#include "MakeComboBoxService.h"

#include "Common/Common.h"

void PrinterHub::App::MakeComboBoxService::FillComboBox(CComboBox& comboBox, const std::set<std::string>& options,
                                                        int selected) const
{
    comboBox.ResetContent();

    for (const auto& value : options)
    {
        comboBox.AddString(Common::ToCString(value));
    }
    int result = comboBox.SetCurSel(selected);

    ASSERT(result != CB_ERR);
}

void PrinterHub::App::MakeComboBoxService::FillComboBox(CComboBox& comboBox,
                                                        const std::vector<std::string>& options, int selected) const
{
    comboBox.ResetContent();

    for (const auto& value : options)
    {
        comboBox.AddString(Common::ToCString(value));
    }
    int result = comboBox.SetCurSel(selected);

    ASSERT(result != CB_ERR);
}
