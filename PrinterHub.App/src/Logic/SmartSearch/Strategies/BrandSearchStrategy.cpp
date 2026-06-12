#include "pch.h"
#include "BrandSearchStrategy.h"

namespace PrinterHub::App
{
    BrandSearchStrategy::BrandSearchStrategy(Core::PrinterHubContext& printerHubContext, const std::string& brandName)
        : m_context(printerHubContext), m_brandName(brandName)
    {
        m_brandNameLower = TO_LOWER(brandName);
    }

    bool BrandSearchStrategy::Matches(const std::shared_ptr<Core::Printer>& printer) const
    {
        std::string pb = TO_LOWER(printer->GetBrand());
        return pb == m_brandNameLower;
    }

    std::string BrandSearchStrategy::GetDisplayLabel() const
    {
        return "Brand -> " + m_brandName;
    }

    std::vector<SearchSuggestion> BrandSearchStrategy::MakeSuggestion(const std::string& input)
    {
        auto inputLower = TO_LOWER(input);
        
        auto brands = m_context.brand_manager().GetBrands();
        std::vector<SearchSuggestion> suggestions;
        for (const auto& brand : brands)
        {
            std::string brandLower = TO_LOWER(brand);
           
            if (brandLower.find(inputLower) != std::string::npos)
            {
                const std::string& capturedBrand = brand; 
                std::string label = "Brand -> " + brand;

                suggestions.push_back({
                    .displayLabel = label,
                    .filterPredicate = [capturedBrand](const std::shared_ptr<Core::Printer>& p)
                    {
                        if (!p) return false;
                        return p->GetBrand() == capturedBrand;
                    }
                });
            }
        }
        
        return suggestions;
    }
}
