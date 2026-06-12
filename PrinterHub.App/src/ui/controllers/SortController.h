#pragma once
#include <map>
#include "core/PrinterHubContext.h"
#include "core/ISortStrategy.h"

namespace PrinterHub::App
{
    class SortController
    {
    public :
        SortController( Core::PrinterHubContext &context);
        ~SortController();
        void Sort(int col);
        void RegisterSortStrategy(int col, Core::ISortStrategy* sortStrategy);
        
    private:
        std::map<int, Core::ISortStrategy*> m_sortLookup;
        Core::PrinterHubContext& m_context;
        int m_lastColumn = -1;
        bool m_ascending = true;
    };
}
