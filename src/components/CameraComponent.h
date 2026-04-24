#pragma once
#include <glm/vec3.hpp>

enum class ProjectionType { Perspective, Orthographic };

struct CameraComponent
{
    glm::vec3      up         { 0.f, 1.f, 0.f };
    float          fovy       { 45.f };
    ProjectionType projection { ProjectionType::Perspective };
    bool           isActive   { false };
};
