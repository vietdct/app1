#include "pch.h"
#include "CMenuManager.h"

#include "ExitAppCommand.h"
#include "ExportFileCommand.h"
#include "ImportFileCommand.h"
#include "OpenFirmwareHistoryCommand.h"
#include "OpenNewPrinterDialogCommand.h"
#include "resource.h"
#include "UndoRedoCommand.h"
#include "OpenManageTicketDialogCommand.h"

BOOL PrinterHub::App::CMenuManager::CreateMenuBar(CWnd* parent)
{
    //m_menu.CreateMenu();
    
    if (!m_menu.LoadMenuW(IDR_MENU_MAIN))
    {
        return FALSE;
    }
    parent->SetMenu(&m_menu);
    return TRUE;
}

void PrinterHub::App::CMenuManager::Execute(UINT menuId)
{
    auto it = m_commands.find(menuId);
    if (it != m_commands.end())
    {
        it->second->Execute();
    }
}


PrinterHub::App::CMenuManager::CMenuManager(const std::shared_ptr<Core::PrinterHubContext>& ctx)
    : m_ctx(ctx)
{
    // menu file import command
    m_commands.try_emplace(ID_IMPORT_CSV, std::make_shared<ImportFileCommand>(FileType::CSV , m_ctx));
    m_commands.try_emplace(ID_IMPORT_TXT, std::make_shared<ImportFileCommand>(FileType::TXT, m_ctx));
    m_commands.try_emplace(ID_IMPORT_BIN, std::make_shared<ImportFileCommand>(FileType::BIN, m_ctx));
    
    // menu file export command
    m_commands.try_emplace(ID_EXPORT_CSV, std::make_shared<ExportFileCommand>(FileType::CSV, m_ctx));
    m_commands.try_emplace(ID_EXPORT_TEXT, std::make_shared<ExportFileCommand>(FileType::TXT, m_ctx));
    m_commands.try_emplace(ID_EXPORT_SNAPSHOTSYSTEMDB, std::make_shared<ExportFileCommand>(FileType::BIN, m_ctx));
    
    // menu - edit 
    m_commands.try_emplace(ID_EDIT_NEWPRINTER, std::make_shared<OpenNewPrinterDialogCommand>(m_ctx));
    m_commands.try_emplace(ID_EDIT_UNDO32791, std::make_shared<UndoRedoCommand>(UndoRedoType::Undo,m_ctx));
    m_commands.try_emplace(ID_EDIT_REDO32792, std::make_shared<UndoRedoCommand>(UndoRedoType::Redo, m_ctx));
    
    // menu - view
    m_commands.try_emplace(ID_VIEW_FIRMWAREHISTORY, std::make_shared<OpenFirmwareHistoryCommand>(m_ctx));

    // menu - ticket
	m_commands.try_emplace(ID_TICKET_MANAGETICKET, std::make_shared<OpenManageTicketDialogCommand>(m_ctx));
    
    // menu - exit
    m_commands.try_emplace(ID_FILE_EXIT, std::make_shared<ExitAppCommand>());
}
