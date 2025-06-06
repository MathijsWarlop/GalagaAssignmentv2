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
    static VisualEffectManager& Get()
    {
        static VisualEffectManager instance;
        return instance;
    }

    void PlayEnemyDeath(dae::GameObject* enemy)
    {
        if (!enemy || enemy->IsMarkedForDeletion())
            return;

        m_TrackedObjects.push_back(enemy); // Track it

        const auto pos = enemy->GetPosition();

        auto explosion = std::make_unique<dae::GameObject>();
        explosion->SetPosition(pos.x + 8.0f, pos.y + 8.0f);

        auto* anim = explosion->AddComponent<dae::SpriteSheetComponent>(
            "baddieDie-SpriteSheet.png", 32, 32, 5, 0.10f);
        anim->SetScale(2.0f);
        anim->SetOffset(-20.0f, -20.0f);

        explosion->AddComponent<dae::SelfDestructComponent>(0.50f);

        if (auto* activeScene = dae::SceneManager::GetInstance().GetActiveScene())
        {
            activeScene->Add(std::move(explosion));
        }
    }


    std::shared_ptr<dae::GameObject> PlayBeamEffect(const glm::vec2& position)
    {
        // Create a unique_ptr first
        auto beamEffectUnique = std::make_unique<dae::GameObject>();
        beamEffectUnique->SetPosition(position.x - 22, position.y + 32);

        auto* beamAnim = beamEffectUnique->AddComponent<dae::SpriteSheetComponent>("BeamAttack-SpriteSheet.png", 50, 80, 15, 0.10f);
        beamAnim->SetScale(1.5f);
        beamAnim->SetPingPong(true);

        beamEffectUnique->AddComponent<dae::SelfDestructComponent>(2.9f);

        // Keep a raw pointer to create shared_ptr later
        dae::GameObject* rawPtr = beamEffectUnique.get();

        // Add to scene (takes ownership)
        dae::SceneManager::GetInstance().GetActiveScene()->Add(std::move(beamEffectUnique));

        // Now create a shared_ptr without deleting the object (use aliasing constructor)
        // Because Scene owns the unique_ptr, so we create a shared_ptr that points to it but does NOT own it
        // WARNING: Make sure the scene lifetime exceeds any use of this shared_ptr!
        std::shared_ptr<dae::GameObject> beamEffectShared(rawPtr, [](dae::GameObject*) { /* do nothing */ });

        return beamEffectShared;
    }

    void CleanupTrackedObjects()
    {
        std::erase_if(m_TrackedObjects, [](dae::GameObject* obj)
            {
                return obj == nullptr || obj->IsMarkedForDeletion();
            });
    }

private:
    VisualEffectManager() = default;

    std::vector<dae::GameObject*> m_TrackedObjects;
};
