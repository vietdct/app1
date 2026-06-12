#include "UndoRedoManager.h"

#include "Controller/EventWrappers/DefinedEvent.h"
#include "core/EventBus.h"

void UndoRedoManager::Execute(const std::shared_ptr<IUndoableCommand>& command, const std::function<void()>& onExecuteComplete)
{
    command->Execute();
    m_undoStack.Push(command);
    while (!m_redoStack.IsEmpty())
    {
        m_redoStack.Pop();
    }
    if (onExecuteComplete)
    {
        onExecuteComplete();
    }
}

void UndoRedoManager::Execute(const std::shared_ptr<IUndoableCommand>& command)
{    command->Execute();
    m_undoStack.Push(command);
    while (!m_redoStack.IsEmpty())
    {
        m_redoStack.Pop();
    }
    EventBus::Get().Publish<UnSaveChangedEvent>();
}

void UndoRedoManager::Undo()
{
    if (m_undoStack.IsEmpty())
    {
        return;
    }
    auto command = m_undoStack.Pop();
    command->Undo();
    m_redoStack.Push(command);
}

void UndoRedoManager::Redo()
{
    if (m_redoStack.IsEmpty())
    {
        return;
    }
    auto command = m_redoStack.Pop();
    command->Execute();
    EventBus::Get().Publish<UnSaveChangedEvent>();
}
