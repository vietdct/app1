#pragma once
#include "core_pch.h"
#include "domain/Printer/Printer.h"
#include "core/ISortStrategy.h"

namespace PrinterHub::Core
{
    class SortByPurchaseDate : public ISortStrategy
    {
    public:
        std::vector<std::shared_ptr<Printer>> Sort(const std::vector<std::shared_ptr<Printer>>& printers) override;
    };
}
