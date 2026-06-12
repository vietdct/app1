#include "pch.h"
#include "UndoRedoCommand.h"

void PrinterHub::App::UndoRedoCommand::Execute()
{
    auto undoMng = m_context->undo_redo_manager();
    switch (m_type) {
        case UndoRedoType::Undo:
            undoMng.Undo();
            break;
        case UndoRedoType::Redo:
            undoMng.Redo();
            break;
    }
}
