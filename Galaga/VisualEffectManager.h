#pragma once
#include "Scene.h"
#include <memory>
#include "GameObject.h"
#include "SpriteSheetComponent.h"
#include "SceneManager.h"
#include "SelfDestructComponent.h"

class VisualEffectManager final
{
public:
    // The beam effect deletes itself after this many seconds; don't use its pointer past that
    static constexpr float BeamEffectLifetime = 2.8f;

    static VisualEffectManager& Get()
    {
        static VisualEffectManager instance;
        return instance;
    }

    void QueueEnemyDeathEffect(const glm::vec2& pos)
    {
        m_queuedEnemyDeathPositions.push_back(pos);
    }

    void QueueEffect(std::unique_ptr<dae::GameObject> effect)
    {
        m_queuedEffects.push_back(std::move(effect));
    }

    void ProcessQueuedEnemyDeaths()
    {
        for (auto& pos : m_queuedEnemyDeathPositions)
        {
            auto explosion = std::make_unique<dae::GameObject>();
            explosion->SetPosition(pos.x + 8.0f, pos.y + 8.0f);

            auto* anim = explosion->AddComponent<dae::SpriteSheetComponent>("baddieDie-SpriteSheet.png", 32, 32, 5, 0.10f);
            anim->SetScale(2.0f);
            anim->SetOffset(-20.0f, -20.0f);
            explosion->AddComponent<dae::SelfDestructComponent>(0.50f);

            m_queuedEffects.push_back(std::move(explosion));
        }
        m_queuedEnemyDeathPositions.clear();
    }

    dae::GameObject* PlayBeamEffect(const glm::vec2& position)
    {
        auto beamEffect = std::make_unique<dae::GameObject>();
        beamEffect->SetPosition(position.x - 22, position.y + 32);

        auto* beamAnim = beamEffect->AddComponent<dae::SpriteSheetComponent>("BeamAttack-SpriteSheet.png", 50, 80, 15, 0.10f);
        beamAnim->SetScale(1.5f);
        beamAnim->SetPingPong(true);

        beamEffect->AddComponent<dae::SelfDestructComponent>(BeamEffectLifetime);

        auto* rawPtr = beamEffect.get();
        // Instead of adding directly, queue it to add safely in LateUpdate:
        QueueEffect(std::move(beamEffect));

        return rawPtr;
    }

    void LateUpdate()
    {
        // First process queued enemy death positions into GameObjects
        ProcessQueuedEnemyDeaths();

        auto scene = dae::SceneManager::GetInstance().GetActiveScene();
        if (!scene)
            return;

        for (auto& effect : m_queuedEffects)
        {
            scene->AddToQueue(std::move(effect));   // This now queues instead of adds to avoid the exception ive been having
        }
        m_queuedEffects.clear();

    }

private:
    VisualEffectManager() = default;

    std::vector<glm::vec2> m_queuedEnemyDeathPositions;
    std::vector<std::unique_ptr<dae::GameObject>> m_queuedEffects;
};
