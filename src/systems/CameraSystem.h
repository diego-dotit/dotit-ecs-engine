#pragma once
#include <raylib.h>
#include <glm/vec3.hpp>
#include "core/System.h"

// A ray in 3D world space, expressed in GLM types so callers outside engine/systems
// do not need to depend on raylib directly.
struct ScreenRay
{
    glm::vec3 origin    { 0.f, 0.f, 0.f };
    glm::vec3 direction { 0.f, 0.f, -1.f };
};

class CameraSystem : public System
{
    Camera3D activeCamera {};
    bool     hasActive    { false };

public:
    void tick(Registry& reg, float dt) override;

    const Camera3D& getActiveCamera() const { return activeCamera; }
    bool            hasActiveCamera() const { return hasActive; }

    // Projects the current mouse cursor position into a world-space ray using the
    // active camera. Returns a zero-direction ray if no camera is active.
    ScreenRay getMouseRay() const;
};
