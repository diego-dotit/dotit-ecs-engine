#pragma once
#include <unordered_map>
#include <typeindex>
#include <memory>
#include <vector>
#include <algorithm>
#include "core/Types.h"
#include "core/ComponentPool.h"
#include "core/IPrefab.h"

class Registry 
{
    uint32_t nextID = 1;
    std::vector<EntityID> freeList; 
    std::unordered_map<std::type_index, std::shared_ptr<IComponentPool>> pools;
    std::unordered_map<std::string, std::unique_ptr<IPrefab>> prefabs;

    template<typename T>
    ComponentPool<T>& getPool() 
    {
        auto key = std::type_index(typeid(T));
        if (!pools.count(key))
        {
            pools[key] = std::make_shared<ComponentPool<T>>();
        }
        return *std::static_pointer_cast<ComponentPool<T>>(pools[key]);
    }

public:
    EntityID createEntity();
    void destroyEntity(EntityID id);

    template<typename T>
    void addComponent(EntityID id, T component) 
    {
        getPool<T>().add(id, std::move(component));
    }

    template<typename T>
    void removeComponent(EntityID id) 
    {
        getPool<T>().remove(id);
    }

    template<typename T>
    T& getComponent(EntityID id) 
    {
        return getPool<T>().get(id);
    }

    template<typename T>
    bool hasComponent(EntityID id) 
    {
        return getPool<T>().has(id);
    }

    template<typename First, typename... Rest>
    std::vector<EntityID> query() 
    {
        std::vector<EntityID> result;

        ComponentPool<First>& firstPool = getPool<First>();

        for (size_t i = 0; i < firstPool.size(); ++i) 
        {
            EntityID id = firstPool.entityAt(i);

            bool hasAll = (hasComponent<Rest>(id) && ...);

            if (hasAll)
            {
                result.push_back(id);
            }
        }

        return result;
    }

    void registerPrefab(std::unique_ptr<IPrefab> prefab);
    void registerPrefabs(std::vector<std::unique_ptr<IPrefab>> prefabs);
    EntityID spawnPrefab(const std::string& name);
};