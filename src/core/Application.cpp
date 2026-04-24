#include <utility>
#include "core/Application.h"

void Application::tick(float dt)
{
    for (auto& s : systems)
    {
        s->tick(registry, dt);
    }
}

void Application::init()
{
    running = true;
    for (auto& s : systems)
    {
        s->init(registry);
    }
}

void Application::shutdown()
{
    for (auto& s : systems)
    {
        s->shutdown(registry);
    }
}

bool Application::isRunning() const
{
    return running;
}

void Application::quit()
{
    running = false;
}

Registry& Application::getRegistry()
{
    return registry;
}

void Application::loadScene(std::unique_ptr<IScene> scene)
{
    if (currentScene != nullptr)
        currentScene->unload(getRegistry());

    currentScene = std::move(scene);

    if (currentScene != nullptr)
        currentScene->load(getRegistry());
}

void Application::unloadScene()
{
    if (currentScene != nullptr)
    {
        currentScene->unload(getRegistry());
        currentScene = nullptr;
    }
}