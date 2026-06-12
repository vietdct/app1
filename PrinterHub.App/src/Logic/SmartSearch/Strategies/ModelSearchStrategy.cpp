#include "pch.h"
#include "ModelSearchStrategy.h"

namespace PrinterHub::App
{
    ModelSearchStrategy::ModelSearchStrategy()
    {
    }

    bool ModelSearchStrategy::Matches(const std::shared_ptr<Core::Printer>& printer) const
    {
        return printer->GetModel().find(m_modelKeyword) != std::string::npos;
    }

    std::string ModelSearchStrategy::GetDisplayLabel() const
    {
        return "Model -> contains '" + m_modelKeyword + "'";
    }

    std::vector<SearchSuggestion> ModelSearchStrategy::MakeSuggestion(const std::string& input)
    {
        m_modelKeyword = input;
        return {
            {
                .displayLabel = GetDisplayLabel(),
                .filterPredicate = [this](const std::shared_ptr<Core::Printer>& p)
                {
                    return Matches(p);
                }
            }
        };
    }
}
