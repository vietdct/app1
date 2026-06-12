#include "SortByStatus.h"

using namespace PrinterHub::Core;

std::vector<std::shared_ptr<Printer>> SortByStatus::Sort(const std::vector<std::shared_ptr<Printer>>& printers)
{
    std::vector<std::shared_ptr<Printer>> result = printers;
    std::ranges::sort(result, [](const std::shared_ptr<Printer>& a, const std::shared_ptr<Printer>& b)
    {
        return a->GetStatus() < b->GetStatus();
    });
    return result;
}
