#pragma once
#include <unordered_map>
#include <glm/vec3.hpp>
#include <Jolt/Jolt.h>
#include <Jolt/Physics/PhysicsSystem.h>
#include <Jolt/Core/TempAllocator.h>
#include <Jolt/Core/JobSystemThreadPool.h>
#include "core/System.h"
#include "core/Types.h"

struct RayHit
{
    bool      hit      { false };
    glm::vec3 position { 0.f, 0.f, 0.f };
    glm::vec3 normal   { 0.f, 1.f, 0.f };
    EntityID  entity   { NULL_ENTITY };
    float     distance { 0.f };
};

class PhysicsSystem : public System
{
    // Jolt internals
    JPH::PhysicsSystem*       world         { nullptr };
    JPH::TempAllocatorImpl*   tempAllocator { nullptr };
    JPH::JobSystemThreadPool* jobSystem     { nullptr };

    // Stores Jolt BodyID (uint32_t) per entity
    std::unordered_map<EntityID, JPH::BodyID> bodyMap;

    // Forces/impulses queued by other systems, applied before each step
    std::unordered_map<EntityID, glm::vec3> pendingForces;
    std::unordered_map<EntityID, glm::vec3> pendingImpulses;

    // Fixed timestep accumulator
    float accumulator { 0.f };
    static constexpr float FIXED_STEP { 1.f / 60.f };

    void createBody(Registry& reg, EntityID e);
    void syncTransforms(Registry& reg);

public:
    void init(Registry& reg)            override;
    void tick(Registry& reg, float dt)  override;
    void shutdown(Registry& reg)        override;

    // API for other systems (e.g. GravitySystem, ShipMovementSystem)
    void applyForce(EntityID e, glm::vec3 force);
    void applyImpulse(EntityID e, glm::vec3 impulse);
    void setVelocity(EntityID e, glm::vec3 velocity);
    void setAngularVelocity(EntityID e, glm::vec3 angularVelocity);
    glm::vec3 getVelocity(EntityID e) const;

    // Cast a ray into the physics world; returns the closest hit
    RayHit castRay(glm::vec3 origin, glm::vec3 direction, float maxDistance = 10000.f) const;
};
