#pragma once
#include "BaseComponent.h"
#include "CollisionSystem.h"

class CollisionSystemUpdaterComponent final : public dae::BaseComponent
{
public:
    CollisionSystemUpdaterComponent(dae::GameObject* pOwner)
        : BaseComponent(pOwner) {
    }

    void Update(float deltaTime)
    {
        CollisionSystem::GetInstance().Update(deltaTime);
    }
    void LateUpdate()
    {

        CollisionSystem::GetInstance().LateUpdate();
    }
};
