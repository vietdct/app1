#include "pch.h"
#include "SmartSearchController.h"
#include "ui/components/LoadingIndicator.h"
#include "Common/Common.h"
#include "afxwin.h"
#include "core/PrinterHubContext.h"

namespace PrinterHub::App
{
    SmartSearchController::SmartSearchController(
        CEdit& editSearch,
        CListBox& listSuggestions,
        PrinterHub::Core::PrinterHubContext& context,
        LoadingIndicator& loadingIndicator)
        : m_editSearch(editSearch),
          m_listSuggestions(listSuggestions),
          m_context(context),
          m_loadingIndicator(loadingIndicator),
          m_smartSearchParser(m_context)
    {
        // Subscribe to suggestion events
        m_receiver.Listen<SuggestionEvent>(this, &SmartSearchController::OnSuggestionChangedEvent);
    }

    SmartSearchController::~SmartSearchController()
    {
    }

    void SmartSearchController::HandleSearchTextChanged()
    {
        if (m_isSelectionSuggested)
        {
            CString cstrText;
            m_editSearch.GetWindowTextW(cstrText);
            if (cstrText.IsEmpty())
            {
                m_isSelectionSuggested = false;
            }
            return;
        }

        // Debounce the search input
        m_debouncer.run(300, [this]()
        {
            CString cstrText;
            m_editSearch.GetWindowTextW(cstrText);
            std::string input = Common::ToStdString(cstrText);

            if (input.empty())
            {
                return;
            }

            PerformSearch(input);
        });
    }

    bool SmartSearchController::HandleKeyPress(int nKey)
    {
        if (!IsSuggestionsVisible())
        {
            return false;
        }

        int nCurSel = m_listSuggestions.GetCurSel();
        int nCount = m_listSuggestions.GetCount();

        switch (nKey)
        {
        case VK_DOWN:
            m_listSuggestions.SetCurSel((nCurSel + 1) % nCount);
            return true;

        case VK_UP:
            m_listSuggestions.SetCurSel((nCurSel - 1 + nCount) % nCount);
            return true;

        case VK_RETURN:
        case VK_TAB:
            ExecuteSelection();
            return true;

        case VK_ESCAPE:
            HideSuggestions();
            return true;

        default:
            return false;
        }
    }

    bool SmartSearchController::IsSuggestionsVisible() const
    {
        return m_listSuggestions.IsWindowVisible() == TRUE;
    }

    std::string SmartSearchController::GetSearchText() const
    {
        CString cstrText;
        m_editSearch.GetWindowTextW(cstrText);
        return Common::ToStdString(cstrText);
    }

    void SmartSearchController::PerformSearch(const std::string& input) const
    {
        auto suggestions = m_smartSearchParser.GenerateSuggestions(
            input);

        SuggestionEvent sev{std::move(suggestions)};
        EventBus::Get().Publish(sev);
    }

    void SmartSearchController::OnSuggestionChangedEvent(const SuggestionEvent& evt)
    {
        m_suggestions = evt.suggestions;

        if (m_suggestions.empty())
        {
            HideSuggestions();
            return;
        }

        UpdateSuggestionsUI();
    }

    void SmartSearchController::UpdateSuggestionsUI()
    {
        m_listSuggestions.ResetContent();
        for (const auto& s : m_suggestions)
        {
            m_listSuggestions.AddString(Common::ToCString(s.displayLabel));
        }

        CRect rectEdit;
        m_editSearch.GetWindowRect(&rectEdit);
        m_editSearch.GetParent()->ScreenToClient(&rectEdit);

        m_listSuggestions.MoveWindow(rectEdit.left, rectEdit.bottom, rectEdit.Width(), 100);
        m_listSuggestions.ShowWindow(SW_SHOW);
        m_listSuggestions.BringWindowToTop();
        m_listSuggestions.SetCurSel(0);
    }

    void SmartSearchController::ExecuteSelection()
    {
        int nCurSel = m_listSuggestions.GetCurSel();
        if (nCurSel != LB_ERR && nCurSel < static_cast<int>(m_suggestions.size()))
        {
            m_isSelectionSuggested = true;
            CString selectedText;
            m_listSuggestions.GetText(nCurSel, selectedText);
            m_editSearch.SetWindowTextW(selectedText);
            HideSuggestions();

            LOG_INFO("User selected suggestion: " << nCurSel << " - " << m_suggestions[nCurSel].displayLabel);

            m_loadingIndicator.StartLoading();

            m_context.printer_manager()->FilterPrinter(m_suggestions[nCurSel].filterPredicate);
        }
    }

    void SmartSearchController::HideSuggestions() const
    {
        m_listSuggestions.ShowWindow(SW_HIDE);
    }
}
