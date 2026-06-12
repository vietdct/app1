#pragma once

#include "core_pch.h"
#include "core/ICommandBase.h"

template <typename T>
class LimitedStack
{
private:
    std::deque<T> m_stack;
    //std::stack<T> m_stack;
    size_t m_maxSize;

public:
    LimitedStack(size_t maxSize) : m_maxSize(maxSize)
    {
    }

    void Push(const T& item)
    {
        if (m_stack.size() >= m_maxSize)
        {
            m_stack.pop_front();
        }
        m_stack.push_back(item);
    }

    T Pop()
    {
        T item = m_stack.back();
        m_stack.pop_back();
        return item;
    }

    bool IsEmpty() const
    {
        return m_stack.empty();
    }

    size_t Size() const
    {
        return m_stack.size();
    }
};


class UndoRedoManager
{
private:
    LimitedStack<std::shared_ptr<IUndoableCommand>> m_undoStack;
    LimitedStack<std::shared_ptr<IUndoableCommand>> m_redoStack;

public:
    UndoRedoManager(const size_t& maxHistory = 20)
        : m_undoStack(maxHistory), m_redoStack(maxHistory)
    {
    }

    void Execute(const std::shared_ptr<IUndoableCommand>& command, const std::function<void()>& onExecuteComplete);
    void Execute(const std::shared_ptr<IUndoableCommand>& command);
    void Undo();
    void Redo();
};
