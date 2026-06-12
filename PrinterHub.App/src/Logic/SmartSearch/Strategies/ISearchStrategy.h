#pragma once
#include "pch.h"
#include "domain/Printer/Printer.h"
#include <memory>

//#include "Logic/SmartSearch/SmartSearchParser.h"

namespace PrinterHub::App
{
    struct SearchSuggestion
    {
        std::string displayLabel;
        std::function<bool(const std::shared_ptr<Core::Printer>&)> filterPredicate;
    };

    // Strategy pattern: Base class for search strategies
    class ISearchStrategy
    {
    public:
        virtual ~ISearchStrategy() = default;
        virtual bool Matches(const std::shared_ptr<Core::Printer>& printer) const = 0;
        virtual std::string GetDisplayLabel() const = 0;
        virtual std::vector<SearchSuggestion> MakeSuggestion(const std::string& input) = 0;
    };
}
