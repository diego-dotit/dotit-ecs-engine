#pragma once
#include "Registry.h"

class System {
public:
    virtual ~System() = default;
    virtual void init(Registry& registry) {}
    virtual void tick(Registry& registry, float deltaTime) = 0;
    virtual void shutdown(Registry& registry) {}
};