#pragma once
#include "pch.h"
#include "Common/Common.h"
#include "domain/Printer/Printer.h"

namespace PrinterHub::App
{
	struct PrinterVM
	{
		CString id;
		CString model;
		CString purchaseDate;
		CString brand;
		CString warranty;
		CString status;

		PrinterVM() = default;

		PrinterVM(const PrinterHub::Core::Printer& printer)
		{
			using namespace PrinterHub::Core;
			id = Common::ToCString(printer.GetId());
			model = Common::ToCString(printer.GetModel());
			purchaseDate = Common::ToCString(printer.GetPurchaseDate());
			brand = Common::ToCString(printer.GetBrand());
			warranty = Common::ToCString(static_cast<int>(printer.GetWarranty()));
			status = Common::ToCString(status_to_string(printer.GetStatus()));
		}

	};
}

