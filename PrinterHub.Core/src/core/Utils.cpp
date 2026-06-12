#include "Utils.h"

#include <combaseapi.h>
#include <filesystem>
#include <iomanip>
#include <locale>
#include <sstream>

std::time_t Utils::StringToTime(const std::string& timeString, const std::string& format)
{
    struct tm tm = {0};
    std::istringstream ss(timeString);
    
    ss >> std::get_time(&tm, format.c_str());
    
    if (ss.fail()) {
        return -1; // Parsing failed
    }

    return mktime(&tm);
}

std::string Utils::TimeToString(const std::time_t& rawtime, const std::string& format)
{
    struct tm timeinfo {}; 
    if (localtime_s(&timeinfo, &rawtime))
    {
        return {};
    }

    std::string s;
    s.reserve(20); // Reserve memory to avoid re-allocation
    
    char buffer[64];
    if (std::strftime(buffer, sizeof(buffer), format.c_str(), &timeinfo)) {
        s = buffer;
    }

    return s;
}


std::string Utils::GenerateUniqueId()
{
    GUID guid;
    CoCreateGuid(&guid);
    WCHAR szGuid[40];
    StringFromGUID2(guid, szGuid, 40);
    std::wstring ws(szGuid);
    std::string result = std::filesystem::path(ws).string();
    return result;
}

size_t Utils::CStringHasher::operator()(const std::string& s) const
{
    std::hash<std::string> hasher;
    return hasher(s);
}

bool Utils::IsEqualIgnoreCase(const std::string& s1, const std::string& s2)
{
    if (s1.length() != s2.length()) return false;
    return std::ranges::equal(s1, s2,
                              [](char a, char b) {
                                  return std::tolower(a) == std::tolower(b);
                              });
    
}

std::string Utils::to_lower(const std::string& s)
{
    std::string result = s;
    std::ranges::transform(result, result.begin(), ::tolower);
    return result;
}
