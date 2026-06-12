#pragma once
#include "ISearchStrategy.h"
#include <string>
#include <algorithm>
#include <cctype>

#include "core/PrinterHubContext.h"

namespace PrinterHub::App
{
    // Concrete Strategy: Search by Brand
    class BrandSearchStrategy : public ISearchStrategy
    {
    private:
        std::string m_brandName;
        std::string m_brandNameLower;
        Core::PrinterHubContext& m_context;
        
    public:
        explicit BrandSearchStrategy(Core::PrinterHubContext& printerHubContext , const std::string& brandName = {});

        bool Matches(const std::shared_ptr<Core::Printer>& printer) const override;
        std::string GetDisplayLabel() const override;
        std::vector<SearchSuggestion> MakeSuggestion(const std::string& input) override;
    };
}

