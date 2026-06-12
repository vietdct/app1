#pragma once
#include "core_pch.h"
#include "define.h"
#include <string>


namespace Utils
{
	std::time_t StringToTime(const std::string& timeString, const std::string& format = TIME_SET_FORMAT);
	std::string TimeToString(const std::time_t& time, const std::string& format = TIME_SET_FORMAT);
    std::string GenerateUniqueId();
    struct CStringHasher {
        size_t operator()(const std::string& s) const;
    };
    
    bool IsEqualIgnoreCase(const std::string& s1, const std::string& s2);
    std::string to_lower(const std::string& s);
    
    template<typename T>
    int index_of(std::vector<T> vec , const T& val)
    {
        auto it = std::find(vec.begin(), vec.end(), val);

        if (it != vec.end())
        {
            int index = static_cast<int>(it - vec.begin());
            return index;
        }
        return -1;
    }
    
    template<typename T>
    int index_of(std::set<T> set , const T& val)
    {
        auto it = std::find(set.begin(), set.end(), val);
        if (it != set.end())
        {
            return static_cast<int>(std::distance(set.begin(), it));
        }
        return -1;
    }
};

