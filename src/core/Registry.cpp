#include "core/Registry.h"
#include <stdexcept>

EntityID Registry::createEntity()
{
    if (!freeList.empty())
    {
        EntityID id = freeList.back();
        freeList.pop_back();
        return id;
    }
    return nextID++;
}

void Registry::destroyEntity(EntityID id)
{
    for (auto& [type, pool] : pools)
    {
        if (pool->has(id))
        {
            pool->remove(id);
        }
    }
    freeList.push_back(id);
}

void Registry::registerPrefab(std::unique_ptr<IPrefab> prefab)
{
    prefabs[prefab->getName()] = std::move(prefab);
}

void Registry::registerPrefabs(std::vector<std::unique_ptr<IPrefab>> prefabs)
{
    for (auto& prefab : prefabs)
    {
        registerPrefab(std::move(prefab));
    }
}

EntityID Registry::spawnPrefab(const std::string& name)
{
    auto it = prefabs.find(name);
    if (it != prefabs.end())
    {
        return it->second->spawn(*this);
    }
    throw std::runtime_error("Prefab not found: " + name);
}
