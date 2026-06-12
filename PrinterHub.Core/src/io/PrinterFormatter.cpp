#include "PrinterFormatter.h"
#include "PrinterFormatter.h"

#include <format>
#include <sstream>

#include "core/Utils.h"

using namespace PrinterHub::Core;

std::string PrinterFormatter::GetHeader()
{
	return "ID,Model,Brand,DateBought,Warranty,Status";
}

std::string PrinterFormatter::Format(const Printer& obj) const
{
    std::ostringstream oss;
    oss << obj.GetId() << ","
        << obj.GetModel() << ","
        << obj.GetBrand() << ","
        << Utils::TimeToString(obj.GetPurchaseDate()) << ","
        << obj.GetWarranty() << ","
        << status_to_string(obj.GetStatus());
    return oss.str();
}
