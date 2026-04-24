## Source File Map

```
src/
├── main.cpp                    # Entry point: window, game loop, registerPrefabs(), addSystems()
├── Config.h                    # Compile-time constants: WINDOW_WIDTH/HEIGHT (1280×720), DEBUG_MODE
├── Actions.h                   # Action enum: CameraOrbit, CameraZoom, DoubleClickTarget
│
├── core/
│   ├── Types.h                 # EntityID (uint32_t), NULL_ENTITY = 0
│   ├── Registry.h/.cpp         # ECS store: createEntity, destroyEntity, addComponent, query, spawnPrefab
│   ├── ComponentPool.h         # Dense vector + sparse map; swap-with-last removal; entityAt(i)
│   ├── System.h                # Abstract: init(), tick(Registry&, float dt), shutdown()
│   ├── Application.h/.cpp      # Owns Registry + systems; scene lifecycle; zero raylib includes
│   ├── IScene.h                # Abstract scene: name, load(Registry&), unload(Registry&)
│   └── IPrefab.h/.cpp          # Abstract prefab: spawn() calls protected build()
│
├── components/
│   ├── Transform3DComponent.h          # position (vec3), rotation (quat), scale (vec3)
│   ├── CameraComponent.h               # up, fov, projection type, active flag
│   ├── MeshRendererComponent.h         # mesh path, color tint (vec4), visible flag
│   ├── TagComponent.h                  # string name/tag
│   ├── HierarchyComponent.h            # parent EntityID + children vector
│   ├── RigidBody3DComponent.h          # Jolt physics body data
│   ├── Collider3DComponent.h           # Jolt collider shape
│   ├── DebugComponent.h                # debug visualization flags
│   ├── ShipControlComponent.h          # empty marker component (player-controlled ship)
│   ├── ShipMovementComponent.h         # movement physics state: targetEntity/Direction, angular/linear velocity+acceleration
│   ├── OrbitCameraComponent.h          # target entity, distance, yaw, pitch, sensitivity, min/maxDistance
│   └── SkyboxComponent.h              # skybox texture/shader state
│
├── systems/
│   ├── CameraSystem.h/.cpp             # syncs active Camera3D from entity data
│   ├── Renderer3DSystem.h/.cpp         # model load/draw/cache; depends on CameraSystem
│   ├── PhysicsSystem.h/.cpp            # Jolt fixed-step; bodyMap (EntityID→JPH::BodyID); syncs Transform3D
│   ├── InputSystem.h                   # InputSystem<TAction>: bind lambdas, ActionState per action
│   ├── DebugSystem.h/.cpp              # debug overlays (conditional on Config::DEBUG_MODE)
│   ├── ShipPlayerControlSystem.h/.cpp  # player input → ShipMovement; depends on InputSystem, CameraSystem, PhysicsSystem
│   ├── ShipOrientationSystem.h/.cpp    # physics-based angular/linear acceleration; depends on PhysicsSystem
│   ├── CameraControllerSystem.h/.cpp  # orbit camera; depends on InputSystem<Action>
│   └── SkyboxSystem.h/.cpp            # skybox render; depends on CameraSystem; path-keyed texture cache
│
├── prefabs/
│   ├── CameraPrefab.h/.cpp             # Transform3D + CameraComponent
│   ├── SpaceShipPrefab.h/.cpp          # Transform3D, Tag, MeshRenderer, ShipControl, ShipMovement, RigidBody3D
│   └── SkyboxPrefab.h/.cpp             # SkyboxComponent entity
│
└── scenes/
    └── BaseScene.h/.cpp                # entry scene; loads camera+spaceship+skybox prefabs; unload() is stub
```