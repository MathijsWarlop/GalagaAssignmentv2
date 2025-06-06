#pragma once
#include "BaseComponent.h"
#include "BulletStatsManager.h"

class BulletStatsHolderComponent final : public dae::BaseComponent
{
public:
    BulletStatsHolderComponent(dae::GameObject* pOwner)
        : BaseComponent{ pOwner }
    {
    }

    BulletStatsManager& GetStatsManager() { return m_Stats; }

private:
    BulletStatsManager m_Stats; 
};


