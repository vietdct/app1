#pragma once
#include <set>

namespace PrinterHub::App
{
    class MakeComboBoxService
    {
    public:
        void FillComboBox(CComboBox& comboBox, const std::set<std::string>& options, int selected = 0) const;
        void FillComboBox(CComboBox& comboBox, const std::vector<std::string>& options, int selected = 0) const;
    };
}
