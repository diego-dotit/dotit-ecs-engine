#include "core/IPrefab.h"
#include "core/Registry.h"

EntityID IPrefab::spawn(Registry& registry)
{
    EntityID entityId = registry.createEntity();
    build(registry, entityId);
    return entityId;
}
