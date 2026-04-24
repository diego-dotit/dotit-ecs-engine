#pragma once
#include <unordered_map>
#include <vector>
#include <cassert>
#include "Types.h"

class IComponentPool {
public:
    virtual ~IComponentPool() = default;
    virtual void remove(EntityID id) = 0;
    virtual bool has(EntityID id) const = 0;
};

template<typename T>
class ComponentPool : public IComponentPool {
    std::vector<T> components;
    std::unordered_map<EntityID, size_t> entityToIndex;
    std::unordered_map<size_t, EntityID> indexToEntity;

public:
    void add(EntityID id, T component) {
        assert(entityToIndex.find(id) == entityToIndex.end()
               && "Entity already has this component type.");

        size_t index = components.size();
        components.push_back(std::move(component));
        entityToIndex[id]    = index;
        indexToEntity[index] = id;
    }

    void remove(EntityID id) override {
        assert(entityToIndex.count(id) && "Entity does not have this component.");

        size_t removedIndex = entityToIndex[id];
        size_t lastIndex    = components.size() - 1;

        if (removedIndex != lastIndex) {
            components[removedIndex] = std::move(components[lastIndex]);

            EntityID lastEntity          = indexToEntity[lastIndex];
            entityToIndex[lastEntity]    = removedIndex;
            indexToEntity[removedIndex]  = lastEntity;
        }

        components.pop_back();
        entityToIndex.erase(id);
        indexToEntity.erase(lastIndex);
    }

    T& get(EntityID id) {
        assert(entityToIndex.count(id) && "Entity does not have this component.");
        return components[entityToIndex.at(id)];
    }

    bool has(EntityID id) const override {
        return entityToIndex.count(id) > 0;
    }

    std::vector<T>& all() {
        return components;
    }

    size_t size() const {
        return components.size();
    }

    EntityID entityAt(size_t index) const {
        auto it = indexToEntity.find(index);
        assert(it != indexToEntity.end() && "Index out of range.");
        return it->second;
    }
};