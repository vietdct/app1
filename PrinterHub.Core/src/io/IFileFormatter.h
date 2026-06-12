#pragma once
#include <memory>
#include <string>
template <typename T>
class IFileFormatter {
public:
    virtual ~IFileFormatter() = default;

    virtual std::string Format(const T& obj) const = 0;

    virtual std::string GetHeader() { return ""; }
};

