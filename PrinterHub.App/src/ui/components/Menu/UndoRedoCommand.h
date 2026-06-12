#pragma once
#include "IMenuCommand.h"
#include "core/PrinterHubContext.h"

namespace PrinterHub::App
{
    enum class UndoRedoType { Undo, Redo };

    class UndoRedoCommand : public IMenuCommand
    {
        std::shared_ptr<Core::PrinterHubContext> m_context;
        UndoRedoType m_type;
        
    public:
        UndoRedoCommand(UndoRedoType type, const std::shared_ptr<Core::PrinterHubContext>& context) : m_context(context), m_type(type) {}
        void Execute() override;
    };
}
