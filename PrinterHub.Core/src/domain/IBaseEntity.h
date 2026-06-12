#pragma once
#include <string>

class IBaseEntity
{
public:
    virtual ~IBaseEntity() = default;
    virtual std::string GetId() const = 0;
};
