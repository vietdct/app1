#include "pch.h"
#include "PrinterValidator.h"

bool PrinterHub::App::PrinterValidator::ValidatePrinter(const CString& model, int warrantyMonth) const
{
    return model.GetLength()> 5 && warrantyMonth >= 0;
}

bool PrinterHub::App::PrinterValidator::ValidatePrinter(const CString& model, int warranty_month, const PrinterHub::Core::BrandName& brand, PrinterHub::Core::Status status) const
{
    if ( model.GetLength() < 5 ) return false;
    if ( warranty_month < 0 ) return false;
    if ( brand.empty() ) return false;
    if ( status == Core::Status::UNKNOW ) return false;
    return true;
}
