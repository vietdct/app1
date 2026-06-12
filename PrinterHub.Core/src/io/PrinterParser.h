#pragma once
#include "FileReader.h"
#include "domain/Printer/Printer.h"
#include "IFileParser.h"

namespace PrinterHub::Core
{
    class PrinterParser : public IFileParser<Printer>
    {
    private:
        Status StringToPrinterStatus(const std::string& status) const;

    public:
        std::pair<std::string, std::shared_ptr<Printer>> Parse(const std::string& line) override;
        bool HasHeader() override { return true; }

    protected:
        std::vector<std::string> Split(const std::string& line) override;
    };
}
