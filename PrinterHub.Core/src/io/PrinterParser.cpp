#include "PrinterParser.h"
#include "core/Utils.h"

using  namespace PrinterHub::Core;

Status PrinterParser::StringToPrinterStatus(const std::string& status) const
{
	return str_to_status(status);
}

 std::pair<std::string, std::shared_ptr<Printer>> PrinterParser::Parse(const std::string& line)
{
		auto columns = Split(line);
		if (columns.size() < 6) {
			return {"", nullptr};
		}
		try {
			const std::string& id = columns[0];
			const std::string& model = columns[1];
			BrandName brand = columns[2];
			std::time_t purchaseDate = Utils::StringToTime(columns[3]);
			int warrantyPeriod = std::stoi(columns[4]);
			
			// trim \r \t \n
			std::string str = columns[5];
			std::erase(str, '\r');
			std::erase(str, '\t');
			std::erase(str, '\n');
			Status status = StringToPrinterStatus(str);
			return { id, Printer::Restore(id, model, brand, purchaseDate, warrantyPeriod, status)};
		}
		catch (const std::exception& e) {
			throw std::invalid_argument("Invalid printer data: " + line + "\n" + e.what());
		}
}

std::vector<std::string> PrinterParser::Split(const std::string& line)
{
	std::vector<std::string> columns;
	std::string_view sv(line); 
	size_t start = 0;
	size_t end = sv.find(',');

	while (end != std::string_view::npos) {
		columns.emplace_back(sv.substr(start, end - start));
		start = end + 1;
		end = sv.find(',', start);
	}
    
	columns.emplace_back(sv.substr(start));
    
	return columns;
}
