#pragma once
#include <string>

class Registry;

class IScene
{
    const std::string name;

public:
    explicit IScene(std::string name) : name(std::move(name)) {}
    virtual ~IScene() = default;

    const std::string& getName() const { return name; }

    virtual void load(Registry& registry) {}
    virtual void unload(Registry& registry) {}
};