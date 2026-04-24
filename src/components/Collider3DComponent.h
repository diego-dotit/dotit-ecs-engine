#pragma once
#include <glm/vec3.hpp>

struct Collider3DComponent
{
    enum class Shape { Box, Sphere, Capsule };

    Shape     shape       { Shape::Box };
    glm::vec3 size        { 1.f, 1.f, 1.f }; // Box: half-extents | Sphere: x = radius | Capsule: x = radius, y = half-height
    glm::vec3 offset      { 0.f, 0.f, 0.f };
    float     friction    { 0.5f };
    float     restitution { 0.f };            // 0 = no bounce, 1 = full bounce
};
