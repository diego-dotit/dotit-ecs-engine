#include "systems/PhysicsSystem.h"
#include "core/Registry.h"
#include "components/RigidBody3DComponent.h"
#include "components/Collider3DComponent.h"
#include "components/Transform3DComponent.h"

#include <Jolt/RegisterTypes.h>
#include <Jolt/Core/Factory.h>
#include <Jolt/Physics/Collision/Shape/BoxShape.h>
#include <Jolt/Physics/Collision/Shape/SphereShape.h>
#include <Jolt/Physics/Collision/Shape/CapsuleShape.h>
#include <Jolt/Physics/Body/BodyCreationSettings.h>
#include <Jolt/Physics/Body/BodyInterface.h>
#include <Jolt/Physics/Collision/BroadPhase/BroadPhaseLayer.h>
#include <Jolt/Physics/Collision/RayCast.h>
#include <Jolt/Physics/Collision/CastResult.h>
#include <Jolt/Physics/Collision/CollisionCollectorImpl.h>
#include <Jolt/Physics/Body/BodyLock.h>
#include <thread>

// ─── Jolt layer setup ────────────────────────────────────────────────────────
// Jolt requires you to define collision layers. Two are enough for most games:
// STATIC  = terrain, planets, non-moving objects
// DYNAMIC = ships, projectiles, debris — things that move and collide

namespace Layers {
    static constexpr JPH::ObjectLayer STATIC  = 0;
    static constexpr JPH::ObjectLayer DYNAMIC = 1;
}

namespace BPLayers {
    static constexpr JPH::BroadPhaseLayer STATIC { 0 };
    static constexpr JPH::BroadPhaseLayer DYNAMIC{ 1 };
}

// Maps object layer → broad phase layer
class BPLayerInterfaceImpl final : public JPH::BroadPhaseLayerInterface
{
public:
    JPH::uint GetNumBroadPhaseLayers() const override { return 2; }

    JPH::BroadPhaseLayer GetBroadPhaseLayer(JPH::ObjectLayer layer) const override
    {
        return layer == Layers::STATIC ? BPLayers::STATIC : BPLayers::DYNAMIC;
    }

#if defined(JPH_EXTERNAL_PROFILE) || defined(JPH_PROFILE_ENABLED)
    const char* GetBroadPhaseLayerName(JPH::BroadPhaseLayer layer) const override
    {
        return layer == BPLayers::STATIC ? "STATIC" : "DYNAMIC";
    }
#endif
};

// Should an object layer collide with a broad phase layer?
class ObjVsBPLayerFilter final : public JPH::ObjectVsBroadPhaseLayerFilter
{
public:
    bool ShouldCollide(JPH::ObjectLayer obj, JPH::BroadPhaseLayer bp) const override
    {
        if (obj == Layers::STATIC)  return bp == BPLayers::DYNAMIC; // static only hits dynamic
        if (obj == Layers::DYNAMIC) return true;                      // dynamic hits everything
        return false;
    }
};

// Should two object layers collide with each other?
class ObjLayerPairFilter final : public JPH::ObjectLayerPairFilter
{
public:
    bool ShouldCollide(JPH::ObjectLayer a, JPH::ObjectLayer b) const override
    {
        if (a == Layers::STATIC)  return b == Layers::DYNAMIC;
        if (a == Layers::DYNAMIC) return true;
        return false;
    }
};

// Stored alongside the PhysicsSystem — Jolt keeps raw pointers to these
static BPLayerInterfaceImpl bpLayerInterface;
static ObjVsBPLayerFilter   objVsBPFilter;
static ObjLayerPairFilter   objLayerPairFilter;

// ─── Init / Shutdown ─────────────────────────────────────────────────────────

void PhysicsSystem::init(Registry& reg)
{
    // Jolt requires these three calls before anything else
    JPH::RegisterDefaultAllocator();
    JPH::Factory::sInstance = new JPH::Factory();
    JPH::RegisterTypes();

    tempAllocator = new JPH::TempAllocatorImpl(16 * 1024 * 1024); // 16 MB scratch

    int threads = std::max(1, (int)std::thread::hardware_concurrency() - 1);
    jobSystem   = new JPH::JobSystemThreadPool(
        JPH::cMaxPhysicsJobs, JPH::cMaxPhysicsBarriers, threads);

    world = new JPH::PhysicsSystem();
    world->Init(
        1024,                // max bodies
        0,                   // body mutex count (0 = auto)
        4096,                // max body pairs
        1024,                // max contact constraints
        bpLayerInterface,
        objVsBPFilter,
        objLayerPairFilter
    );

    world->SetGravity(JPH::Vec3::sZero()); // no world gravity — space
}

void PhysicsSystem::shutdown(Registry& reg)
{
    if (world)
    {
        JPH::BodyInterface& bi = world->GetBodyInterface();
        for (auto& [e, bodyID] : bodyMap)
        {
            bi.RemoveBody(bodyID);
            bi.DestroyBody(bodyID);
        }
        bodyMap.clear();
    }

    delete world;         world         = nullptr;
    delete jobSystem;     jobSystem     = nullptr;
    delete tempAllocator; tempAllocator = nullptr;

    JPH::UnregisterTypes();
    delete JPH::Factory::sInstance;
    JPH::Factory::sInstance = nullptr;
}

// ─── Body creation ───────────────────────────────────────────────────────────

void PhysicsSystem::createBody(Registry& reg, EntityID e)
{
    auto& rb  = reg.getComponent<RigidBody3DComponent>(e);
    auto& col = reg.getComponent<Collider3DComponent>(e);
    auto& xfm = reg.getComponent<Transform3DComponent>(e);

    // Build collision shape
    JPH::ShapeRefC shape;
    switch (col.shape)
    {
        case Collider3DComponent::Shape::Sphere:
            shape = new JPH::SphereShape(col.size.x);
            break;
        case Collider3DComponent::Shape::Capsule:
            shape = new JPH::CapsuleShape(col.size.y, col.size.x); // half-height, radius
            break;
        case Collider3DComponent::Shape::Box:
        default:
            shape = new JPH::BoxShape(JPH::Vec3(col.size.x, col.size.y, col.size.z));
            break;
    }

    JPH::EMotionType motionType = rb.isKinematic
        ? JPH::EMotionType::Kinematic
        : JPH::EMotionType::Dynamic;

    JPH::ObjectLayer layer = rb.isKinematic ? Layers::STATIC : Layers::DYNAMIC;

    JPH::RVec3 pos(xfm.position.x, xfm.position.y, xfm.position.z);
    JPH::Quat  rot(xfm.rotation.x, xfm.rotation.y, xfm.rotation.z, xfm.rotation.w);

    JPH::BodyCreationSettings settings(shape, pos, rot, motionType, layer);
    settings.mLinearDamping         = rb.linearDamping;
    settings.mAngularDamping        = rb.angularDamping;
    settings.mGravityFactor         = rb.useGravity ? 1.f : 0.f;
    settings.mFriction              = col.friction;
    settings.mRestitution           = col.restitution;
    settings.mOverrideMassProperties = JPH::EOverrideMassProperties::CalculateInertia;
    settings.mMassPropertiesOverride.mMass = rb.mass;
    settings.mLinearVelocity = JPH::Vec3(rb.initialVelocity.x, rb.initialVelocity.y, rb.initialVelocity.z);

    JPH::BodyInterface& bi = world->GetBodyInterface();
    JPH::Body*          body = bi.CreateBody(settings);
    if (body == nullptr)
    {
        fprintf(stderr, "PhysicsSystem: body limit reached, entity %u has no physics body\n", e);
        return;
    }
    bi.AddBody(body->GetID(), JPH::EActivation::Activate);

    bodyMap[e] = body->GetID();
}

// ─── Tick ────────────────────────────────────────────────────────────────────

void PhysicsSystem::tick(Registry& reg, float dt)
{
    JPH::BodyInterface& bi = world->GetBodyInterface();

    // Lazy-create bodies for newly spawned entities
    for (EntityID e : reg.query<RigidBody3DComponent, Collider3DComponent, Transform3DComponent>())
    {
        if (bodyMap.find(e) == bodyMap.end())
            createBody(reg, e);
    }

    // Apply queued forces (from GravitySystem, ShipMovementSystem, etc.)
    for (auto& [e, force] : pendingForces)
    {
        auto it = bodyMap.find(e);
        if (it != bodyMap.end())
            bi.AddForce(it->second, JPH::Vec3(force.x, force.y, force.z));
    }
    pendingForces.clear();

    for (auto& [e, impulse] : pendingImpulses)
    {
        auto it = bodyMap.find(e);
        if (it != bodyMap.end())
            bi.AddImpulse(it->second, JPH::Vec3(impulse.x, impulse.y, impulse.z));
    }
    pendingImpulses.clear();

    // Step simulation (fixed timestep)
    accumulator += dt;
    while (accumulator >= FIXED_STEP)
    {
        world->Update(FIXED_STEP, 1, tempAllocator, jobSystem);
        accumulator -= FIXED_STEP;
    }

    // Write Jolt results back to ECS transforms
    syncTransforms(reg);
}

void PhysicsSystem::syncTransforms(Registry& reg)
{
    JPH::BodyInterface& bi = world->GetBodyInterface();

    for (auto& [e, bodyID] : bodyMap)
    {
        if (!reg.hasComponent<Transform3DComponent>(e)) continue;
        if (!bi.IsActive(bodyID)) continue; // skip sleeping bodies

        JPH::RVec3 pos = bi.GetPosition(bodyID);
        JPH::Quat  rot = bi.GetRotation(bodyID);

        auto& xfm      = reg.getComponent<Transform3DComponent>(e);
        xfm.position   = { pos.GetX(), pos.GetY(), pos.GetZ() };
        xfm.rotation   = { rot.GetW(), rot.GetX(), rot.GetY(), rot.GetZ() }; // glm::quat brace-init order is {w, x, y, z}
    }
}

// ─── Public API for other systems ────────────────────────────────────────────

void PhysicsSystem::applyForce(EntityID e, glm::vec3 force)
{
    pendingForces[e] += force; // accumulate — multiple systems can apply forces same frame
}

void PhysicsSystem::applyImpulse(EntityID e, glm::vec3 impulse)
{
    pendingImpulses[e] += impulse;
}

void PhysicsSystem::setVelocity(EntityID e, glm::vec3 velocity)
{
    auto it = bodyMap.find(e);
    if (it == bodyMap.end()) return;
    world->GetBodyInterface().SetLinearVelocity(
        it->second, JPH::Vec3(velocity.x, velocity.y, velocity.z));
}

void PhysicsSystem::setAngularVelocity(EntityID e, glm::vec3 angularVelocity)
{
    auto it = bodyMap.find(e);
    if (it == bodyMap.end()) return;
    world->GetBodyInterface().SetAngularVelocity(
        it->second, JPH::Vec3(angularVelocity.x, angularVelocity.y, angularVelocity.z));
}

glm::vec3 PhysicsSystem::getVelocity(EntityID e) const
{
    auto it = bodyMap.find(e);
    if (it == bodyMap.end()) return {};
    JPH::Vec3 v = world->GetBodyInterface().GetLinearVelocity(it->second);
    return { v.GetX(), v.GetY(), v.GetZ() };
}

RayHit PhysicsSystem::castRay(glm::vec3 origin, glm::vec3 direction, float maxDistance) const
{
    JPH::RRayCast ray {
        JPH::RVec3(origin.x, origin.y, origin.z),
        JPH::Vec3(direction.x, direction.y, direction.z) * maxDistance
    };

    JPH::RayCastResult result;
    if (!world->GetNarrowPhaseQuery().CastRay(ray, result))
        return {};

    // Convert fraction → world position
    JPH::RVec3 hitPos = ray.GetPointOnRay(result.mFraction);

    // Reverse-lookup bodyID → EntityID
    EntityID hitEntity = NULL_ENTITY;
    for (auto& [e, bodyID] : bodyMap)
    {
        if (bodyID == result.mBodyID) { hitEntity = e; break; }
    }

    // Get surface normal — requires a body lock
    glm::vec3 normal { 0.f, 1.f, 0.f };
    {
        JPH::BodyLockRead lock(world->GetBodyLockInterface(), result.mBodyID);
        if (lock.Succeeded())
        {
            JPH::Vec3 n = lock.GetBody().GetWorldSpaceSurfaceNormal(
                result.mSubShapeID2, JPH::Vec3(hitPos));
            normal = { n.GetX(), n.GetY(), n.GetZ() };
        }
    }

    return RayHit {
        .hit      = true,
        .position = { hitPos.GetX(), hitPos.GetY(), hitPos.GetZ() },
        .normal   = normal,
        .entity   = hitEntity,
        .distance = result.mFraction * maxDistance,
    };
}
