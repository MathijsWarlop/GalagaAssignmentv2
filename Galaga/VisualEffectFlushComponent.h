#pragma once
#include "Component.h"
#include "VisualEffectManager.h"

class VisualEffectUpdateComponent final : public dae::BaseComponent
{
public:
    VisualEffectUpdateComponent(dae::GameObject* owner) : BaseComponent(owner) {}

    void LateUpdate() override
    {
        //std::cout << "cout";
        VisualEffectManager::Get().LateUpdate();
    }
};