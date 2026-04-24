# CLAUDE.md

C++ ECS game engine project. Always check actual files — docs may lag behind code.

## Build

```bash
bash scripts/build-mac.sh
bash scripts/build-linux.sh
./build/EcsGame
```

Expands to: `cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE=vcpkg/scripts/buildsystems/vcpkg.cmake -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_BUILD_TYPE=Debug && cmake --build build --parallel`

No test suite. No lint. Debug builds use AddressSanitizer.

## Stack

C++20, CMake 3.20+, vcpkg. macOS arm64 primary.
- **Raylib 5.5** — windowing/rendering
- **JoltPhysics 5.5.0** — 3D rigid body physics
- **GLM 1.0.3** — all math (`vec2/vec3/vec4/quat`)
- **Dear ImGui, spdlog** — linked, not yet actively used
- **Box2D** — linked, not used

vcpkg deps: `raylib, glfw3, glm, imgui, joltphysics, spdlog, nlohmann-json`

## Source File Map
Structure of the project is in STRUCTURE.md. READ ONLY when needed. Do not bloat context with it.

## ECS Architecture

```cpp
// Registry API
EntityID e = registry.createEntity();
registry.addComponent<Transform3DComponent>(e, { .position = {1,0,0} });
auto& t = registry.getComponent<Transform3DComponent>(e);
auto entities = registry.query<RareComponent, CommonComponent>(); // rarest pool first
registry.destroyEntity(e); // removes all components via IComponentPool::remove()

// Prefab API
registry.registerPrefab(std::make_unique<SpaceShipPrefab>());
registry.spawnPrefab("space_ship");

// System injection (app.addSystem<T> returns T&)
auto& physics = app.addSystem<PhysicsSystem>();
auto& input   = app.addSystem<InputSystem<Action>>();
app.addSystem<ShipPlayerControlSystem>(input, cameraSystem, physics);
```

**Game loop** (`main.cpp`): `InitWindow` → `registerPrefabs` → `addSystems` → `app.init()` → `app.loadScene()` → while loop: `BeginDrawing` → `app.tick(dt)` → `EndDrawing` → `app.shutdown()` → `CloseWindow`.

**ComponentPool:** dense `std::vector` + sparse entity→index map. Swap-with-last on removal. Never cache a raw dense index across frames — any removal may invalidate it.

## Conventions

**Naming:** `XxxComponent`, `XxxSystem`, `XxxPrefab`, `XxxScene` suffixes; `I` prefix for interfaces (`IScene`, `IPrefab`, `IComponentPool`). PascalCase types, camelCase members/methods/locals, `SCREAMING_SNAKE_CASE` config constants. Prefab name strings snake_case: `"space_ship"`, `"skybox"`, `"camera"`.

**Headers:** `#pragma once` universally. Include paths relative to `src/`. `.cpp` includes own header first.

**Components:** pure data structs — no methods, no constructors, no logic. C++11 in-class defaults + C++20 designated initializers at call sites. All state that persists between frames lives in components, not systems.

**Logging:** spdlog (`spdlog::info`, `spdlog::warn`). Never `std::cout` in production code.

**Ownership:** `unique_ptr` for owned resources; `shared_ptr<IComponentPool>` for type-erased pools in Registry.

## Rules

- `<raylib.h>` only in `main.cpp` and renderer/skybox `.cpp` files — never in component headers or non-renderer system headers
- Components are pure data: no methods, no logic, no virtual functions
- Systems own no persistent state beyond dependency references — all game state lives in components
- Always check actual files before creating new ones
- Put rarest component type first in `registry.query<>()` calls for performance
- Use spdlog, never `std::cout`
