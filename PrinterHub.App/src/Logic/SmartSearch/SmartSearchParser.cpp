#include "pch.h"
#include "SmartSearchParser.h"
#include <algorithm>
#include <cctype>

#include "Strategies/BrandSearchStrategy.h"
#include "Strategies/DateSearchStrategy.h"
#include "Strategies/ModelSearchStrategy.h"

namespace PrinterHub::App
{
    SmartSearchParser::SmartSearchParser(Core::PrinterHubContext& printerHubContext)
        : m_printerHubContext(printerHubContext)
    {
        m_strategies.push_back(std::make_shared<DateSearchStrategy>());
        m_strategies.push_back(std::make_shared<BrandSearchStrategy>(printerHubContext));
        m_strategies.push_back(std::make_shared<ModelSearchStrategy>());
    }

    std::vector<SearchSuggestion> SmartSearchParser::GenerateSuggestions(const std::string& input) const
    {
        std::vector<SearchSuggestion> suggestions;

        for (auto& searching : m_strategies)
        {
            auto strategySuggestions = searching->MakeSuggestion(input);
            if (!strategySuggestions.empty())
            {
                suggestions.insert(suggestions.end(), strategySuggestions.begin(), strategySuggestions.end());
            }
        }

        return suggestions;
    }

    bool SmartSearchParser::IsNumeric(const std::string& str) const
    {
        if (str.empty())
            return false;
        return std::ranges::all_of(str, [](unsigned char c) { return std::isdigit(c); });
    }

    int SmartSearchParser::GetYearFromInput(const std::time_t& input) const
    {
        struct tm timeinfo = {};
        std::time_t tmp = input;
        (void)localtime_s(&timeinfo, &tmp);
        return timeinfo.tm_year + 1900;
    }

}
