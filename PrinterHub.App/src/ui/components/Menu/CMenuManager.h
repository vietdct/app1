#pragma once
#include "IMenuCommand.h"
#include "core/PrinterHubContext.h"

namespace PrinterHub::App
{
    class CMenuManager  
    {
    public:
        CMenuManager(const std::shared_ptr<Core::PrinterHubContext>& ctx);
        BOOL CreateMenuBar(CWnd* parent );
        void Execute(UINT menuId);
    private:
        std::map<UINT, std::shared_ptr<IMenuCommand>> m_commands;

        CMenu m_menu;
        std::shared_ptr<Core::PrinterHubContext> m_ctx;
    
    };
}
