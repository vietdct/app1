#pragma once

#include <fstream>
#include <sstream>

#include "core_pch.h"
#include "IFileParser.h"

class FileReader
{
private:
    template <typename T>
    static std::vector<std::pair<std::string, std::shared_ptr<T>>> InternalRead(
        const std::string& path, const std::shared_ptr<IFileParser<T>>& parser)
    {
        std::vector<std::pair<std::string, std::shared_ptr<T>>> result;

        std::ifstream file(path, std::ios::in | std::ios::binary);

        if (file.is_open())
        {
            bool isFirstLine = true;
            std::string line;

            while (std::getline(file, line))
            {
                if (std::empty(line)) continue;

                if (isFirstLine && parser->HasHeader())
                {
                    isFirstLine = false;
                    continue; // Skip header
                }
                isFirstLine = false;

                auto obj = parser->Parse(line);
                if (obj.second != nullptr)
                {
                    result.push_back(std::move(obj));
                }
            }
        }
        return result;
    }

public:
    template <typename T>
    static std::vector<std::shared_ptr<T>> LoadAsVector(
        const std::string& filePath,
        std::shared_ptr<IFileParser<T>> parser)
    {
        std::vector<std::shared_ptr<T>> result;

        auto parsed = InternalRead(filePath, parser);
        std::transform(parsed.begin(), parsed.end(), std::back_inserter(result),
                       [](const auto& p) { return p.second; });
        return result;
    }

    template <typename T>
    static std::unordered_map<std::string, std::vector<std::shared_ptr<T>>> LoadAsMap(
        const std::string& filePath,
        std::shared_ptr<IFileParser<T>> parser)
    {
        std::vector<std::shared_ptr<T>> result;

        auto parsed = InternalRead(filePath, parser);
        std::unordered_map<std::string, std::vector<std::shared_ptr<T>>> resultMap;
        for (auto& [id, item] : parsed)
        {
            resultMap[id].push_back(std::move(item));
        }
        return resultMap;
    }

private:
    std::string line;

    // static std::string trim(const std::string& s) {
    //     auto start = s.find_first_not_of(" \t\r\n");
    //     auto end = s.find_last_not_of(" \t\r\n");
    //     return (start == std::string::npos) ? "" : s.substr(start, end - start + 1);
    // }
    // static std::vector<std::string> SplitCsvLine(const std::string &line) {
    //     std::vector<std::string> cols;
    //     std::stringstream ss(line);
    //     std::string token;
    //
    //     while (std::getline(ss, token, ',')) {
    //         cols.push_back(trim(token));
    //     }
    //
    //     if (!line.empty() && line.back() == ',') {
    //         cols.emplace_back("");
    //     }
    //
    //     return cols;
    // }
};
