#pragma once
#include <string>
#include <set>
#include "core/Utils.h"
#include "core/define.h"
// define enum here
#ifndef PRINTERHUB_ENUM_STATUS
#define PRINTERHUB_ENUM_STATUS

#define PRINTER_STATUS_LIST(V) \
    V(ACTIVE)                  \
    V(IN_SERVICE)              \
    V(MAINTAIN)                \
    V(RETIRED)                 \
    V(UNKNOW)

#define TICKET_STATUS_LIST(V)  \
    V(ACTIVE)                  \
    V(RESOLVED)                \
    V(UNKNOW)

namespace PrinterHub::Core
{
    enum class Status
    {
#define AS_ENUM(name) name,
        PRINTER_STATUS_LIST(AS_ENUM)
#undef AS_ENUM
    };

    inline const char* printer_status_strings[] =
    {
#define AS_STRING(name) #name,
        PRINTER_STATUS_LIST(AS_STRING)
#undef AS_STRING
    };

    inline const std::set<std::string> set_printer_status =
    {
#define AS_STRING(name) #name,
        PRINTER_STATUS_LIST(AS_STRING)
#undef AS_STRING
    };

    inline const char* status_to_string(Status s)
    {
        return printer_status_strings[static_cast<int>(s)];
    }

    inline Status str_to_status(const std::string& status)
    {
#define AS_IF_COMPARE(name) if (Utils::IsEqualIgnoreCase(status, #name)) return Status::name;
        PRINTER_STATUS_LIST(AS_IF_COMPARE)
#undef AS_IF_COMPARE

            return Status::UNKNOW;
    }

    enum class TicketStatus
    {
#define AS_ENUM(name) name,
        TICKET_STATUS_LIST(AS_ENUM)
#undef AS_ENUM
    };

    inline const char* ticket_status_strings[] =
    {
#define AS_STRING(name) #name,
        TICKET_STATUS_LIST(AS_STRING)
#undef AS_STRING
    };

    inline const std::set<std::string> set_ticket_status =
    {
#define AS_STRING(name) #name,
        TICKET_STATUS_LIST(AS_STRING)
#undef AS_STRING
    };

    inline const char* ticket_status_to_string(TicketStatus s)
    {
        return ticket_status_strings[static_cast<int>(s)];
    }

    inline TicketStatus str_to_ticket_status(const std::string& status)
    {
#define AS_IF_COMPARE(name) if (Utils::IsEqualIgnoreCase(status, #name)) return TicketStatus::name;
        TICKET_STATUS_LIST(AS_IF_COMPARE)
#undef AS_IF_COMPARE

            return TicketStatus::UNKNOW;
    }
}

#endif // PRINTERHUB_ENUM_STATUS