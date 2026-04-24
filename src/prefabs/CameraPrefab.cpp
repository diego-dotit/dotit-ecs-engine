#include "prefabs/CameraPrefab.h"
#include "core/Registry.h"
#include "components/CameraComponent.h"
#include "components/Transform3DComponent.h"
#include "components/DebugComponent.h"
#include "components/TagComponent.h"

CameraPrefab::CameraPrefab() : IPrefab("camera") {}

void CameraPrefab::build(Registry& registry, EntityID entityId)
{
    registry.addComponent(entityId, TagComponent{ .name = "Camera" });
    registry.addComponent(entityId, Transform3DComponent{});
    registry.addComponent(entityId, CameraComponent{});
    registry.addComponent(entityId, DebugComponent{});
};