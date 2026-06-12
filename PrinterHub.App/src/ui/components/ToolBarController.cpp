#include "pch.h"
#include "ToolBarController.h"

#include "resource.h"
#include "Logic/Serializer/PrinterDataSerializer.h"
#include "Logic/Service/SnapshotService.h"
#include "Menu/OpenNewPrinterDialogCommand.h"

using namespace PrinterHub::App;

void ToolBarController::Initialize()
{
    if (!m_wndToolBar.CreateEx(m_parentWnd, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP
    | CBRS_GRIPPER | CBRS_TOOLTIPS | CBRS_FLYBY | CBRS_SIZE_DYNAMIC, 
    CRect(0, 0, 0, 0), AFX_IDW_TOOLBAR))
    {
        LOG_INFO("Failed to create toolbar.");
        return;
    }
    if (!m_wndToolBar.LoadToolBar(IDR_TOOLBAR_MAIN))
    {
        LOG_INFO("Failed to Load toolbar.");
        return;
    }
    
    CBitmap bmp;
    bmp.LoadBitmap(IDB_BITMAP_TOOLBAR);
    
    m_toolBarImageList.Create(48, 48, ILC_COLOR24 | ILC_MASK, 5, 1); 
    m_toolBarImageList.Add(&bmp, RGB(255, 0, 255));
    m_wndToolBar.GetToolBarCtrl().SetImageList(&m_toolBarImageList);
    m_parentWnd->RepositionBars(AFX_IDW_CONTROLBAR_FIRST, AFX_IDW_CONTROLBAR_LAST, 0);
}

void ToolBarController::HandleNewPrinter() const
{
    auto cmd = std::make_unique<OpenNewPrinterDialogCommand>(m_context);
    cmd->Execute();
}

void ToolBarController::HandleOpenFile()
{
    SnapshotService snapService;
    snapService.Load(_T("system_data.bin"), m_context);
}

void ToolBarController::HandleSaveFile() const
{
    SnapshotService snapService;
    snapService.Save(_T("system_data.bin"), m_context);
    EventBus::Get().Publish<SaveAllChangedEvent>();
}

void ToolBarController::HandleUndo() const
{
    m_context->undo_redo_manager().Undo();
}

void ToolBarController::HandleRedo() const
{
    m_context->undo_redo_manager().Redo();
}
