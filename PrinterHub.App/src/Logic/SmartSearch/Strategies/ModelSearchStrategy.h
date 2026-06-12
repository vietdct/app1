#pragma once
#include "ISearchStrategy.h"
#include <string>

#include "core/PrinterHubContext.h"

namespace PrinterHub::App
{
    // Concrete Strategy: Search by Model
    class ModelSearchStrategy : public ISearchStrategy
    {
    private:
        std::string m_modelKeyword;
    public:
        ModelSearchStrategy();
        
        bool Matches(const std::shared_ptr<Core::Printer>& printer) const override;
        std::string GetDisplayLabel() const override;
        std::vector<SearchSuggestion> MakeSuggestion(const std::string& input)  override;
    };
}

