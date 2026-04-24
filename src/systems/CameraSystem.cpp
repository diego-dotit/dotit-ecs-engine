#include "systems/CameraSystem.h"
#include "core/Registry.h"
#include "components/CameraComponent.h"
#include "components/Transform3DComponent.h"

ScreenRay CameraSystem::getMouseRay() const
{
    // Return a default (zero-direction) ray when no camera is available so callers
    // can guard on hasActiveCamera() before using the result.
    if (!hasActive)
        return ScreenRay{};

    Vector2 mousePos = GetMousePosition();
    // GetScreenToWorldRay converts 2D screen coordinates to a 3D world-space ray
    // relative to the given camera.
    Ray rlRay = GetScreenToWorldRay(mousePos, activeCamera);

    return ScreenRay{
        { rlRay.position.x,  rlRay.position.y,  rlRay.position.z  },
        { rlRay.direction.x, rlRay.direction.y, rlRay.direction.z }
    };
}

void CameraSystem::tick(Registry& reg, float dt)
{
    hasActive = false;

    for (EntityID e : reg.query<CameraComponent, Transform3DComponent>())
    {
        CameraComponent&     cam = reg.getComponent<CameraComponent>(e);
        if (!cam.isActive) continue;

        Transform3DComponent& xfm = reg.getComponent<Transform3DComponent>(e);

        glm::vec3 forward = xfm.rotation * glm::vec3(0.f, 0.f, -1.f);
        glm::vec3 up      = xfm.rotation * cam.up;

        activeCamera.position   = { xfm.position.x, xfm.position.y, xfm.position.z };
        activeCamera.target     = {
            xfm.position.x + forward.x,
            xfm.position.y + forward.y,
            xfm.position.z + forward.z
        };
        activeCamera.up         = { up.x, up.y, up.z };
        activeCamera.fovy       = cam.fovy;
        activeCamera.projection = (cam.projection == ProjectionType::Perspective)
                                    ? CAMERA_PERSPECTIVE
                                    : CAMERA_ORTHOGRAPHIC;

        hasActive = true;
        break;
    }
};
