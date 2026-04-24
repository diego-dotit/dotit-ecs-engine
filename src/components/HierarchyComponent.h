#pragma once
#include <vector>
#include "core/Types.h"

struct HierarchyComponent
{
    EntityID              parent   { NULL_ENTITY };
    std::vector<EntityID> children {};
};
