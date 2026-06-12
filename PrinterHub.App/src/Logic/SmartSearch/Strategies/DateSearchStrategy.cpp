#include "pch.h"
#include "DateSearchStrategy.h"
#include <sstream>
#include <algorithm>
#include <cctype>

namespace PrinterHub::App
{
    // Helper function: Check if string contains only digits
    static bool IsNumericStrHelper(const std::string& str)
    {
        if (str.empty())
            return false;
        return std::ranges::all_of(str, [](unsigned char c) { return std::isdigit(c); });
    }

    // Helper function: Split string by delimiter
    static std::vector<std::string> SplitStringHelper(const std::string& str, char delimiter)
    {
        std::vector<std::string> tokens;
        std::stringstream ss(str);
        std::string token;
        while (std::getline(ss, token, delimiter))
        {
            tokens.push_back(token);
        }
        return tokens;
    }

    bool DateSearchStrategy::IsNumericStr(const std::string& str)
    {
        return IsNumericStrHelper(str);
    }

    std::vector<std::string> DateSearchStrategy::SplitString(const std::string& str, char delimiter)
    {
        return SplitStringHelper(str, delimiter);
    }
    
    DateSearchStrategy::DateSearchStrategy()
        : m_year(0), m_month(0), m_day(0), m_format(DateFormat::YearOnly)
    {
    }

    bool DateSearchStrategy::CorverInput(const std::string& dateInput)
    {
        // Reset values
        m_year = 0;
        m_month = 0;
        m_day = 0;

        std::vector<std::string> parts = SplitString(dateInput, '-');

        bool isValid = false;

        if (parts.size() == 1)
        {
            // Format: YYYY
            if (IsNumericStr(parts[0]) && parts[0].length() == 4)
            {
                m_year = std::stoi(parts[0]);
                m_format = DateFormat::YearOnly;
                isValid = m_year > 1990 && m_year < 2100;
            }
        }
        else if (parts.size() == 2)
        {
            // Format: YYYY-MM
            if (IsNumericStr(parts[0]) && IsNumericStr(parts[1]) && parts[0].length() == 4)
            {
                m_year = std::stoi(parts[0]);
                m_month = std::stoi(parts[1]);
                m_format = DateFormat::MonthYear;
                isValid = m_month >= 1 && m_month <= 12 && m_year > 1990 && m_year < 2100;
            }
        }
        else if (parts.size() == 3)
        {
            // Format: YYYY-MM-dd
            if (IsNumericStr(parts[0]) && IsNumericStr(parts[1]) && IsNumericStr(parts[2])
                && parts[0].length() == 4)
            {
                m_year = std::stoi(parts[0]);
                m_month = std::stoi(parts[1]);
                m_day = std::stoi(parts[2]);
                m_format = DateFormat::FullDate;
                isValid = m_day >= 1 && m_day <= 31 && m_month >= 1 && m_month <= 12
                    && m_year > 1990 && m_year < 2100;
            }
        }

        return isValid;
    }

    bool DateSearchStrategy::Matches(const std::shared_ptr<Core::Printer>& printer) const
    {
        // Convert time_t to tm struct
        struct tm timeinfo = {};
        // Avoid taking address of a temporary: copy purchase date into a local time_t
        std::time_t purchase = printer->GetPurchaseDate();
        (void)localtime_s(&timeinfo, &purchase);

        int printerYear = timeinfo.tm_year + 1900;
        int printerMonth = timeinfo.tm_mon + 1; // tm_mon is 0-11
        int printerDay = timeinfo.tm_mday;

        switch (m_format)
        {
        case DateFormat::YearOnly:
            return printerYear == m_year;
        case DateFormat::MonthYear:
            return printerMonth == m_month && printerYear == m_year;
        case DateFormat::FullDate:
            return printerDay == m_day && printerMonth == m_month && printerYear == m_year;
        }
        return false;
    }

    std::string DateSearchStrategy::GetDisplayLabel() const
    {
        std::string formatStr;
        switch (m_format)
        {
        case DateFormat::YearOnly:
            formatStr = std::to_string(m_year);
            break;
        case DateFormat::MonthYear:
            formatStr = std::to_string(m_year) + "-" + std::to_string(m_month);
            break;
        case DateFormat::FullDate:
            formatStr = std::to_string(m_year) + "-" + std::to_string(m_month) + "-"
                + std::to_string(m_day);
            break;
        }
        return "Purchase Date -> " + formatStr;
    }

    std::vector<SearchSuggestion> DateSearchStrategy::MakeSuggestion(const std::string& input)
    {
        if (!CorverInput(input))
        {
             // Invalid date input, return empty suggestion
             return {};
        }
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
