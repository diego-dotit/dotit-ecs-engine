#pragma once
#include <unordered_map>
#include <string>
#include <raylib.h>
#include "core/System.h"
#include "systems/CameraSystem.h"

class Renderer3DSystem : public System
{
    CameraSystem&                          cameraSystem;
    std::unordered_map<std::string, Model> modelCache;

    Model& getOrLoadModel(const std::string& path);

public:
    explicit Renderer3DSystem(CameraSystem& cameraSystem);

    void tick(Registry& reg, float dt) override;
    void shutdown(Registry& reg) override;
};
