// Core
#include <raylib.h>
#include <iostream>
#include "Config.h"
#include "core/Application.h"

// Engine systems
#include "systems/CameraSystem.h"
#include "systems/Renderer3DSystem.h"
#include "systems/PhysicsSystem.h"
#include "systems/DebugSystem.h"

// Engine prefabs
#include "prefabs/CameraPrefab.h"

// Scenes
#include "scenes/Scene.h"

// Prefabs
#include "prefabs/CameraPrefab.h"

// Systems
#include "Actions.h"
#include "systems/InputSystem.h"

// ------------------------- Function Declarations -----------------------
std::unique_ptr<IScene> getEntryScene();
void registerPrefabs(Application& app);
void addSystems(Application& app);
bool IsMouseDoubleLeftClicked();

// ----------------------- Entry Scene -----------------------
std::unique_ptr<IScene> getEntryScene()
{
    return std::make_unique<Scene>("Scene");
}

// ----------------------- Prefabs -----------------------
void registerPrefabs(Application& app)
{
    Registry& registry = app.getRegistry();

    registry.registerPrefab(std::make_unique<CameraPrefab>());
}

// ----------------------- Systems -----------------------
void addSystems(Application& app)
{
    auto& physicsSystem = app.addSystem<PhysicsSystem>();
    auto& inputSystem = app.addSystem<InputSystem<Action>>();
    auto& cameraSystem = app.addSystem<CameraSystem>();
    app.addSystem<Renderer3DSystem>(cameraSystem);
}

// ------------------------ Core-----------------------
int main()
{
    InitWindow(Config::WINDOW_WIDTH, Config::WINDOW_HEIGHT, Config::WINDOW_TITLE);
    SetTargetFPS(60);

    Application app;

    registerPrefabs(app);
    addSystems(app);

    if (Config::DEBUG_MODE)
    {
        app.addSystem<DebugSystem>();
    }

    app.init();
    app.loadScene(getEntryScene());

    float lastTime = GetTime();

    while (!WindowShouldClose() && app.isRunning())
    {
        float now = GetTime();
        float dt  = now - lastTime;
        lastTime  = now;

        BeginDrawing();
        ClearBackground(BLACK);

        app.tick(dt);

        EndDrawing();
    }

    app.shutdown();
    CloseWindow();
    return 0;
}
