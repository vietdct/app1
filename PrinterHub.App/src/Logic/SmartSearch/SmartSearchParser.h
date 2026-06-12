#pragma once
#include "pch.h"
#include "Strategies/ISearchStrategy.h"

#include "core/PrinterHubContext.h"

namespace PrinterHub::App
{
    class SmartSearchParser
    {
    public:
        SmartSearchParser(Core::PrinterHubContext& printerHubContext);

        std::vector<SearchSuggestion> GenerateSuggestions(const std::string& input) const;
        bool IsNumeric(const std::string& str) const;
        int GetYearFromInput(const std::time_t& input) const;

    private:
        std::vector<std::shared_ptr<ISearchStrategy>> m_strategies;
        Core::PrinterHubContext& m_printerHubContext;
    };
}
