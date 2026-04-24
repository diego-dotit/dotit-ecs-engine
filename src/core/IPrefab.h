#pragma once
#include <string>
#include "core/Types.h"

class Registry;

class IPrefab
{
    std::string name;
    virtual void build(Registry& registry, EntityID entityId) = 0;
public:
    explicit IPrefab(std::string name) : name(std::move(name)) {}
    virtual ~IPrefab() = default;

    const std::string& getName() const { return name; }

    EntityID spawn(Registry& registry);
};