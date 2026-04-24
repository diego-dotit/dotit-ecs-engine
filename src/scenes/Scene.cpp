// Core
#include "core/Registry.h"
#include "scenes/Scene.h"

// Engine components
#include "components/Transform3DComponent.h"
#include "components/CameraComponent.h"

void Scene::load(Registry& registry)
{
    EntityID camera = registry.spawnPrefab("camera");

    Transform3DComponent& camTransform = registry.getComponent<Transform3DComponent>(camera);
    camTransform.position = { 0.f, 0.f, 100.f };
    CameraComponent& camComp = registry.getComponent<CameraComponent>(camera);
    camComp.isActive = true;
}

void Scene::unload(Registry& registry)
{
    // Clean up resources, entities, etc.
}