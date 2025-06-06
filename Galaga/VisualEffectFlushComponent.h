#pragma once
#include "Component.h"
#include "VisualEffectManager.h"

class VisualEffectFlushComponent final : public dae::BaseComponent
{
public:
    VisualEffectFlushComponent(dae::GameObject* owner) : BaseComponent(owner) {}

    void Update(float) override
    {
        //VisualEffectManager::Get().FlushEffectsToScene();
    }
};