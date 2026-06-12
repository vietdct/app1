#pragma once
#include <memory>
#include <vector>

template <typename T>
class IFileParser {
public:
    virtual ~IFileParser() = default;

    virtual std::pair<std::string, std::shared_ptr<T>>  Parse(const std::string& line) = 0;
    
    virtual bool HasHeader() { return false; }
    protected:
    virtual std::vector<std::string> Split(const std::string& line) = 0;
};
