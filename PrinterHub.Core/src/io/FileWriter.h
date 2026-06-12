#pragma once

#include "IFileFormatter.h"
#include <fstream>
#include <memory>
#include <ios>

template <typename T>
class FileWriter
{
public:
    template<typename Element>
    static bool Save(
        std::string filePath,
        const std::vector<Element>& data,
        std::shared_ptr<IFileFormatter<T>> formatter,
        int mode = std::ios::out | std::ios::binary)
    {
        std::ofstream file( filePath, mode);
        if (!file.is_open()) {
            return false;
        }

        // 1. Ghi Header nếu có
        std::string header = formatter->GetHeader();
        if (!std::empty(header)) {
            file.write((header + "\n").c_str(), header.length() + 1);
        }

        // 2. Ghi từng dòng dữ liệu
        for (const auto& obj : data) {
            const T& value = deref(obj); 
            std::string line = formatter->Format(value);
            file.write((line + "\n").c_str(), line.length() + 1);
        }

        return true;
    }
private:
    static const T& deref(const T& v) { return v; }
    static const T& deref(const std::shared_ptr<T>& v) { return *v; }
    static const T& deref(const T* v) { return *v; }
    static const T& deref(const std::reference_wrapper<const T>& v) { return v.get(); }
};

