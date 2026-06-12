#pragma once
#include <ATLComTime.h>
#include <set>
#include <string>
#include "core/Utils.h"

namespace PrinterHub::Core
{
    typedef std::string BrandName;
    
    class BrandManager
    {
    public:
        BrandName operator[](size_t index) const;
        bool Add(const BrandName& brandName);
        void Save();
        void Load();
        const std::set<BrandName>& GetBrands() const;
        bool IsBrandExist(const BrandName& brandName) const;
        size_t Size() const;
        void TryAdd(const std::string& brand);

    private:
        std::set<BrandName> m_brands;
    };
}

// #ifndef PRINTERHUB_ENUM_BRAND
// #define PRINTERHUB_ENUM_BRAND
// // define enum here
// #define PRINTER_BRAND_LIST(V) \
// 	V(HP)                  \
// 	V(CANON)              \
// 	V(EPSON)                 \
// 	V(OTHER)
//
// namespace PrinterHub::Core
// {
// 	enum class BrandName {
// #define AS_ENUM(name) name,
// 		PRINTER_BRAND_LIST(AS_ENUM)
// #undef AS_ENUM
// 	};
//
// 	inline const char* printer_brand_strings[] = {
// #define AS_STRING(name) #name,
// 		PRINTER_BRAND_LIST(AS_STRING)
// #undef AS_STRING
// 	};
// 	
// 	inline const size_t brand_count = std::size(printer_brand_strings);
//
// 	inline const char* brand_to_string(BrandName s) {
// 		return printer_brand_strings[static_cast<int>(s)];
// 	}
//
// 	inline BrandName str_to_brand(const std::string& brandNameStr) {
// #define AS_IF_COMPARE(name) if (Utils::IsEqualIgnoreCase(brandNameStr, #name)) return BrandName::name;
// 		PRINTER_BRAND_LIST(AS_IF_COMPARE)
// #undef AS_IF_COMPARE
// 		return BrandName::OTHER;
// 	}
// }
// #endif // PRINTERHUB_ENUM_IMPLEMENTATION
