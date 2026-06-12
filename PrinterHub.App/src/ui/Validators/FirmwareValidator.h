#pragma once

class FirmwareValidator
{
public:
    bool ValidateFirmware(const CString& name, const CString& version, const CString& bytes) const;
};
