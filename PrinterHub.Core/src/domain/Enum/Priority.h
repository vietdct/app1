
#pragma once
#include "core_pch.h"
#include <string>
#include "core/Utils.h"

#ifndef PRINTERHUB_ENUM_PRIORITY
#define PRINTERHUB_ENUM_PRIORITY

namespace PrinterHub::Core
{
    // define enum here
#ifndef PRINTER_PRIORITY_LIST
#define PRINTER_PRIORITY_LIST(V) \
    V(LOW)                  \
    V(MEDIUM)              \
    V(HIGH)                \
    V(CRITICAL)
#endif

    enum class Priority {
#define AS_ENUM(name) name,
        PRINTER_PRIORITY_LIST(AS_ENUM)
#undef AS_ENUM
    };

    inline const char* PrinterPriorityStrings[] = {
#define AS_STRING(name) #name,
        PRINTER_PRIORITY_LIST(AS_STRING)
#undef AS_STRING
    };

    inline const char* priority_to_string(Priority s)
    {
        return PrinterPriorityStrings[static_cast<int>(s)];
    }

    inline Priority str_to_priority(const std::string& priority)
    {
#define AS_IF_COMPARE(name) if (Utils::IsEqualIgnoreCase(priority, #name)) return Priority::name;
        PRINTER_PRIORITY_LIST(AS_IF_COMPARE)
#undef AS_IF_COMPARE
        return Priority::LOW;
    }

}

#endif // PRINTERHUB_ENUM_PRIORITY
