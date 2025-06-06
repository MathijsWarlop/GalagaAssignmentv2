#pragma once
#include "WaveManager.h"
#include "Scene.h"
#include "BaseComponent.h"

class WaveManagerComponent : public dae::BaseComponent
{
public:
    explicit WaveManagerComponent(dae::GameObject* owner)
        : BaseComponent(owner)
    {
    }

    void Initialize(dae::Scene& scene)
    {
        m_Manager.Initialize(scene);
    }

    void Update(float deltaTime) override
    {
        m_Manager.Update(deltaTime);
    }

    void LateUpdate() override
    {
        m_Manager.LateUpdate();
    }

    void TriggerRandomAttacks()
    {
        m_Manager.TriggerRandomAttacks();
    }

    void SpawnWave(int waveNumber)
    {
        m_Manager.SpawnWave(waveNumber);
    }

    void SkipCurrentWave()
    {
        m_Manager.SkipCurrentWave();
    }

private:
    WaveManager m_Manager;
};
