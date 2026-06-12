#pragma once
#include "Logic/SmartSearch/SmartSearchParser.h"

namespace PrinterHub::App
{
    struct SuggestionEvent
    {
        std::vector<SearchSuggestion> suggestions;
    };
    
    struct PrinterDataSerializedEvent{};
}
