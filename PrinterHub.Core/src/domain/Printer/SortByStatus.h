#pragma once
#include "core_pch.h"
#include "Printer.h"
#include "core/ISortStrategy.h"

namespace PrinterHub::Core
{
    class SortByStatus : 
    public
    ISortStrategy
    {
        public
        :
        std::vector<std::shared_ptr<Printer>> Sort(const std::vector<std::shared_ptr<Printer>>& printers) override;
    };
}
