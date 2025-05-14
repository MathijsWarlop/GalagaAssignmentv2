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
		if (!enemy) return; // Check if the enemy is valid

        auto pos = enemy->GetPosition();
        auto explosion = std::make_shared<dae::GameObject>();
        explosion->SetPosition(pos.x+8, pos.y+8);

        auto* anim = explosion->AddComponent<dae::SpriteSheetComponent>("baddieDie-SpriteSheet.png", 32, 32, 5, 0.10f);
        anim->SetScale(2.0f); // Make it twice as big

        anim->SetOffset(-20.0f, -20.0f); // Center the animation around the enemy
        explosion->AddComponent<dae::SelfDestructComponent>(0.50f);

        // Accessing the active scene through the SceneManager instance
        dae::SceneManager& sceneManager = dae::SceneManager::GetInstance();
        dae::Scene* activeScene = sceneManager.GetActiveScene();

        if (activeScene)
        {
            activeScene->Add(explosion);  // Add explosion to the scene
        }

        
    }

private:
    VisualEffectManager() = default;
};
