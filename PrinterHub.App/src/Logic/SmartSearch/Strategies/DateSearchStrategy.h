#pragma once
#include "ISearchStrategy.h"
#include <string>
#include <ctime>

#include "core/PrinterHubContext.h"

namespace PrinterHub::App
{
    // Concrete Strategy: Search by PurchaseDate
    // Supports formats: YYYY-MM-dd, YYYY-MM, YYYY
    class DateSearchStrategy : public ISearchStrategy
    {
    public:
        enum class DateFormat
        {
            YearOnly,        // YYYY
            MonthYear,       // YYYY-MM
            FullDate         // YYYY-MM-dd
        };

        int m_year;
        int m_month;       // 1-12, or 0 if not specified
        int m_day;         // 1-31, or 0 if not specified
        DateFormat m_format;
        
        DateSearchStrategy();
        bool CorverInput(const std::string& dateInput);
        //DateSearchStrategy(const std::string& str);
        

        bool Matches(const std::shared_ptr<Core::Printer>& printer) const override;
        std::string GetDisplayLabel() const override;
        std::vector<SearchSuggestion> MakeSuggestion(const std::string& input) override;

    private:
        static bool IsNumericStr(const std::string& str);
        static std::vector<std::string> SplitString(const std::string& str, char delimiter);
    };
}

