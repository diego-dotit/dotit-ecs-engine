#include <raylib.h>
#include "systems/DebugSystem.h"
#include "components/DebugComponent.h"
#include "components/Transform3DComponent.h"
#include "components/TagComponent.h"
#include "Config.h"

void DebugSystem::tick(Registry& registry, float deltaTime)
{
    int textPosY = 30;
    int fontSize = 12;

    std::string debugText = std::string(Config::WINDOW_TITLE) + " - v" + Config::VERSION;
    DrawText(debugText.c_str(), 5, textPosY, fontSize, GREEN);
    DrawFPS(1, 1);
    textPosY += fontSize;

    if(Config::DEBUG_ENTITY_LIST)
    {
        DrawText("-- Entity list", 5, textPosY += fontSize, fontSize, GREEN);
        for (EntityID e : registry.query<Transform3DComponent>())
        {
            if(registry.hasComponent<TagComponent>(e))
            {
                TagComponent& tag = registry.getComponent<TagComponent>(e);
                std::string entityInfo = tag.name + " (" + std::to_string(e) + ") - Vec3 {X:" +
                    std::to_string(registry.getComponent<Transform3DComponent>(e).position.x) + ", Y: " +
                    std::to_string(registry.getComponent<Transform3DComponent>(e).position.y) + ", Z: " +
                    std::to_string(registry.getComponent<Transform3DComponent>(e).position.z) + "} Rot {Pitch: " +
                    std::to_string(registry.getComponent<Transform3DComponent>(e).rotation.x) + ", Yaw: " +
                    std::to_string(registry.getComponent<Transform3DComponent>(e).rotation.y) + ", Roll: " +
                    std::to_string(registry.getComponent<Transform3DComponent>(e).rotation.z) + "}";
                DrawText(entityInfo.c_str(), 5, textPosY += fontSize, fontSize, GREEN);
            }
            else
            {
                std::string entityInfo = "(" + std::to_string(e) + ") - ";
                DrawText(entityInfo.c_str(), 5, textPosY += fontSize, fontSize, GREEN);
            }
        }

        textPosY += fontSize;
    }
    
    for (EntityID e : registry.query<DebugComponent>())
    {
        DebugComponent& debug = registry.getComponent<DebugComponent>(e);

        if(!debug.messages.empty())
        {
            textPosY += fontSize;
        }

        for (const std::string& message : debug.messages)
        {
            DrawText(message.c_str(), 5, textPosY += fontSize + 0, fontSize, GREEN);
        }

        debug.messages.clear();
    }
}