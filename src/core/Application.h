#pragma once
#include <vector>
#include <memory>
#include "core/Registry.h"
#include "core/System.h"
#include "core/IPrefab.h"
#include "core/IScene.h"

class Application {
    Registry registry;
    std::vector<std::unique_ptr<System>> systems;
    bool running = false;
    std::unique_ptr<IScene> currentScene = nullptr;

public:
    template<typename T, typename... Args>
    T& addSystem(Args&&... args) 
    {
        auto system = std::make_unique<T>(std::forward<Args>(args)...);
        T& ref = *system;
        systems.push_back(std::move(system));
        return ref;
    }

    void tick(float dt);
    void init();
    void shutdown();
    bool isRunning() const;
    void quit();
    Registry& getRegistry();
    void loadScene(std::unique_ptr<IScene> scene);
    void unloadScene();
};