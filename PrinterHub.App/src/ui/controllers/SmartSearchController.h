#pragma once

#include "pch.h"
#include "Logic/SmartSearch/SmartSearchParser.h"
#include "Logic/Debouncer.h"
#include "core/EventBus.h"
#include "Events/DefinedEvent.h"
#include <memory>

class CEdit;
class CListBox;

namespace PrinterHub::Core
{
    class PrinterHubContext;
}

namespace PrinterHub::App
{
    class LoadingIndicator;  // Forward declaration

    class SmartSearchController
    {
    public:
        SmartSearchController(
            CEdit& editSearch,
            CListBox& listSuggestions,
            Core::PrinterHubContext& context,
            LoadingIndicator& loadingIndicator);

        ~SmartSearchController();

        void HandleSearchTextChanged();

        bool HandleKeyPress(int nKey);

        bool IsSuggestionsVisible() const;

        std::string GetSearchText() const;

    private:
        // UI control references
        CEdit& m_editSearch;
        CListBox& m_listSuggestions;

        PrinterHub::Core::PrinterHubContext& m_context;

        LoadingIndicator& m_loadingIndicator;

        // Search and parsing
        SmartSearchParser m_smartSearchParser;
        Debouncer m_debouncer;
        std::vector<SearchSuggestion> m_suggestions;

        // State tracking
        bool m_isSelectionSuggested;

        EventBus::Receiver m_receiver;

        void OnSuggestionChangedEvent(const SuggestionEvent& evt);

        void ExecuteSelection();

        void PerformSearch(const std::string& input) const;

        void UpdateSuggestionsUI();

        void HideSuggestions() const;
    };
}





