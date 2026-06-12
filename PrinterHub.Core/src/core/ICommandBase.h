#pragma once

class ICommandBase
{
public:
    virtual void Execute() = 0;
    virtual ~ICommandBase() = default;
};

class IUndoableCommand : public ICommandBase
{
public:
    virtual ~IUndoableCommand() override = default;
    virtual void Undo() = 0;
};
