#pragma once
#include "pch.h"
#include "Common/Common.h"
#include "domain/Firmware/FirmwarePackage.h"

namespace PrinterHub::App
{
	struct FirmwareVM
	{
		CString id;
		CString name;
		CString version;
		CString size_bytes;
		CString brand;

		FirmwareVM() = default;

		FirmwareVM(const PrinterHub::Core::FirmwarePackage& firmware)
		{
			using namespace PrinterHub::Core;
			id = Common::ToCString(firmware.GetId());
			name = Common::ToCString(firmware.getName());
			version = Common::ToCString(firmware.getVersion());
			size_bytes = Common::ToCString(static_cast<int>(firmware.getSizeByte()));
			brand = Common::ToCString(firmware.GetBrand());
		}

	};
}

