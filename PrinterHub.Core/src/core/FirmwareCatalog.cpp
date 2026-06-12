#include "FirmwareCatalog.h"

using namespace PrinterHub::Core;
//initialize static member
FirmwareCatalog *FirmwareCatalog::instance_ = nullptr;
std::once_flag FirmwareCatalog::onceFlag_;

FirmwareCatalog& FirmwareCatalog::GetInstance()
{
    std::call_once(onceFlag_, []() { instance_ = new FirmwareCatalog(); });
    return *instance_;
}

FirmwareCatalog::~FirmwareCatalog()
{
    delete instance_;
}

