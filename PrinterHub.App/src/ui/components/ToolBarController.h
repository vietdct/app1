#pragma once
#include "core/PrinterHubContext.h"

namespace PrinterHub::App
{
    class ToolBarController
    {
    private:
        CToolBar m_wndToolBar;
        CImageList m_toolBarImageList;
        CWnd* m_parentWnd;
        
        //core context instance
         std::shared_ptr<Core::PrinterHubContext> m_context;
    
    public:
        ToolBarController(CWnd* parentWnd , const std::shared_ptr<Core::PrinterHubContext>& context) : m_parentWnd(parentWnd) , m_context(context) {  }
        void Initialize();
        void HandleNewPrinter() const;
        void HandleOpenFile();
        void HandleSaveFile() const;
        void HandleUndo() const;
        void HandleRedo() const;
    };
}
