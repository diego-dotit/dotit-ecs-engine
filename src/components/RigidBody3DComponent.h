#pragma once
#include <glm/vec3.hpp>

struct RigidBody3DComponent
{
    float     mass            { 1.f };
    float     linearDamping   { 0.f };   // drag — small value (0.01) gives space-like drift feel
    float     angularDamping  { 0.f };
    glm::vec3 initialVelocity { 0.f, 0.f, 0.f };
    bool      isKinematic     { false }; // true = you control position, physics only collides
    bool      useGravity      { false }; // world gravity — false for space
};
