#pragma once
#include "core/IPrefab.h"

class CameraPrefab : public IPrefab
{
public:
    CameraPrefab();

protected:
    void build(Registry& registry, EntityID entityId) override;
};