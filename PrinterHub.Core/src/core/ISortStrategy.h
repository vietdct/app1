#pragma once
#include  "core_pch.h"
namespace PrinterHub::Core
{
    class Printer;
    class ISortStrategy
    {
    public:
        virtual ~ISortStrategy() = default;
        virtual std::vector<std::shared_ptr<Printer>> Sort(const std::vector<std::shared_ptr<Printer>>& printers) = 0;
    };
}
