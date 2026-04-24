#pragma once
#include "core/IScene.h"

class Scene : public IScene
{
public:
    explicit Scene(std::string name) : IScene(std::move(name)) {}

    void load(Registry& registry) override;
    void unload(Registry& registry) override;
};