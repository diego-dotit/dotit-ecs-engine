#pragma once
#include <string>
#include <glm/vec4.hpp>

struct MeshRendererComponent
{
    std::string meshPath;
    glm::vec4   tint    { 1.f, 1.f, 1.f, 1.f };
    bool        visible { true };
};
