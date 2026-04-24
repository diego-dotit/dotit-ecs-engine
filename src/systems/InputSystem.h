#pragma once
#include <functional>
#include <map>
#include <glm/vec2.hpp>
#include <raylib.h>
#include "core/System.h"

using InputBinding = std::function<float()>;

struct ActionState
{
    float value    { 0.f };
    bool  pressed  { false };
    bool  held     { false };
    bool  released { false };
    bool  blocked  { false };
};

template<typename TAction>
class InputSystem : public System
{
    std::map<TAction, InputBinding> bindings;
    std::map<TAction, ActionState>  states;
    glm::vec2                       _mouseDelta { 0.f, 0.f };

public:
    void bind(TAction action, InputBinding binding)
    {
        bindings[action] = std::move(binding);
    }

    void tick(Registry& reg, float dt) override
    {
        Vector2 delta = GetMouseDelta();
        _mouseDelta   = { delta.x, delta.y };

        for (auto& [action, binding] : bindings)
        {
            ActionState& state = states[action];

            float previous = state.value;
            float current  = binding();

            state.value    = current;
            state.blocked  = false;
            state.pressed  = (previous == 0.f && current != 0.f);
            state.held     = (current != 0.f);
            state.released = (previous != 0.f && current == 0.f);
        }
    }

    float getValue(TAction action) const
    {
        auto it = states.find(action);
        if (it == states.end() || it->second.blocked) return 0.f;
        return it->second.value;
    }

    bool isPressed(TAction action) const
    {
        auto it = states.find(action);
        if (it == states.end() || it->second.blocked) return false;
        return it->second.pressed;
    }

    bool isHeld(TAction action) const
    {
        auto it = states.find(action);
        if (it == states.end() || it->second.blocked) return false;
        return it->second.held;
    }

    bool isReleased(TAction action) const
    {
        auto it = states.find(action);
        if (it == states.end() || it->second.blocked) return false;
        return it->second.released;
    }

    void block(TAction action)
    {
        states[action].blocked = true;
    }

    glm::vec2 mouseDelta() const
    {
        return _mouseDelta;
    }
};
