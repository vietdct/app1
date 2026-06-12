#include "SortByModelName.h"

using namespace PrinterHub::Core;

std::vector<std::shared_ptr<Printer>> SortByModelName::Sort(const std::vector<std::shared_ptr<Printer>>& printers)
{
    auto result = printers;
    std::ranges::sort(result, [](const std::shared_ptr<Printer>& a, const std::shared_ptr<Printer>& b)
    {
        return a->GetModel() < b->GetModel();
    });
    return result;
}
