#pragma once
#include "core/System.h"

class DebugSystem : public System
{
public:
    void tick(Registry& registry, float deltaTime) override;
};