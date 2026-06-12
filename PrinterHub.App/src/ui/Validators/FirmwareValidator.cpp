#include "pch.h"
#include "FirmwareValidator.h"
#include <tchar.h> 

bool FirmwareValidator::ValidateFirmware(const CString& name, const CString& version, const CString& bytes) const
{
    if (name.IsEmpty() || version.IsEmpty() || bytes.IsEmpty()) {
        return false;
    }

    for (int i = 0; i < bytes.GetLength(); ++i) {
        if (!_istdigit(bytes[i])) {
        }
    }
    return true;
}