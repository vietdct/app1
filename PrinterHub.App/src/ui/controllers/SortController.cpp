#include "pch.h"
#include "SortController.h"
#include "core/ISortStrategy.h"

PrinterHub::App::SortController::SortController( Core::PrinterHubContext& context)
    :m_context(context)
{
}

PrinterHub::App::SortController::~SortController()
{
    while (!m_sortLookup.empty())
    {
        auto it = m_sortLookup.begin();
        m_sortLookup.erase(it);
        delete it->second;
    }
}

void PrinterHub::App::SortController::Sort(int col)
{
    if (m_lastColumn != col)
    {
        m_lastColumn = col;
        m_ascending = true;
    }
    else
    {
        m_ascending = !m_ascending;
    }
    auto it = m_sortLookup.find(col);
    if (it != m_sortLookup.end())
    {
        m_context.printer_manager()->SetSortStrategy(it->second, m_ascending, nullptr);
    }
}

void PrinterHub::App::SortController::RegisterSortStrategy(int col, Core::ISortStrategy* sortStrategy)
{
    m_sortLookup[col] = sortStrategy;
}
