#pragma once
#include "IFileFormatter.h"
#include "domain/Printer/Printer.h"

namespace PrinterHub::Core
{
	class PrinterFormatter : public IFileFormatter<Printer>
	{
	public:
		std::string GetHeader() override;
		std::string Format(const Printer& obj) const override;
	};
}

