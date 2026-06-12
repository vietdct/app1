#pragma once
#include "domain/Enum/Brand.h"
#include "domain/Enum/PrinterStatus.h"

namespace PrinterHub::App
{
    class PrinterValidator
    {
    public:
        bool ValidatePrinter(const CString& model, int warrantyMonth) const;
        bool ValidatePrinter(const CString& model, int warranty_month, const PrinterHub::Core::BrandName& brand, PrinterHub::Core::Status status) const;
    };
}
