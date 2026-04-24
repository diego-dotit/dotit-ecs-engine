#include "systems/Renderer3DSystem.h"
#include "core/Registry.h"
#include "components/MeshRendererComponent.h"
#include "components/Transform3DComponent.h"
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

Renderer3DSystem::Renderer3DSystem(CameraSystem& cameraSystem)
    : cameraSystem(cameraSystem)
{}

Model& Renderer3DSystem::getOrLoadModel(const std::string& path)
{
    auto it = modelCache.find(path);
    if (it == modelCache.end())
    {
        modelCache[path] = LoadModel(path.c_str());
        it = modelCache.find(path);
    }
    return it->second;
}

void Renderer3DSystem::tick(Registry& reg, float dt)
{
    if (!cameraSystem.hasActiveCamera()) return;

    BeginMode3D(cameraSystem.getActiveCamera());

    for (EntityID e : reg.query<MeshRendererComponent, Transform3DComponent>())
    {
        MeshRendererComponent& mesh = reg.getComponent<MeshRendererComponent>(e);
        if (!mesh.visible || mesh.meshPath.empty()) continue;

        Transform3DComponent& xfm   = reg.getComponent<Transform3DComponent>(e);
        Model&                model = getOrLoadModel(mesh.meshPath);

        float     halfAngle = glm::acos(glm::clamp(xfm.rotation.w, -1.f, 1.f));
        float     angle     = glm::degrees(2.f * halfAngle);
        float     sinHalf   = glm::sin(halfAngle);
        glm::vec3 axis      = (sinHalf > 0.0001f)
                                ? glm::vec3(xfm.rotation.x, xfm.rotation.y, xfm.rotation.z) / sinHalf
                                : glm::vec3(0.f, 1.f, 0.f);

        Vector3 position     = { xfm.position.x, xfm.position.y, xfm.position.z };
        Vector3 rotationAxis = { axis.x, axis.y, axis.z };
        Vector3 scale        = { xfm.scale.x, xfm.scale.y, xfm.scale.z };
        Color   tint         = {
            (unsigned char)(mesh.tint.r * 255.f),
            (unsigned char)(mesh.tint.g * 255.f),
            (unsigned char)(mesh.tint.b * 255.f),
            (unsigned char)(mesh.tint.a * 255.f)
        };

        DrawModelEx(model, position, rotationAxis, angle, scale, tint);
    }

    EndMode3D();
}

void Renderer3DSystem::shutdown(Registry& reg)
{
    for (auto& [path, model] : modelCache)
    {
        UnloadModel(model);
    }
    modelCache.clear();
}
