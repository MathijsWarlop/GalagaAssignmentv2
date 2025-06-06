#pragma once
#include "BaseComponent.h"
#include "GameObject.h"
#include <vector>
#include <memory>
#include "scene.h"
#include "BulletComponent.h"
#include "ColliderComponent.h"
#include "CollisionSystem.h"
#include "BulletPool.h"

class BulletPoolComponent : public dae::BaseComponent
{
public:
    BulletPoolComponent(dae::GameObject* owner, dae::Scene* scene, size_t maxBullets)
        : BaseComponent(owner), m_Scene(scene), m_BulletPool(maxBullets) {
    }

    void Initialize()
    {
        m_BulletPool.Initialize([this]() {
            auto bullet = std::make_unique<dae::GameObject>();
            bullet->SetTexture("bullet.png");
            bullet->SetTag(ObjectTag::Bullet);
            bullet->SetPosition(-100, -100); // Off-screen start
            bullet->AddComponent<ColliderComponent>(16.f, 16.f);

            auto* bulletRaw = bullet.get();

            // Add BulletComponent without callbacks
            bullet->AddComponent<dae::BulletComponent>(-300.f);

            CollisionSystem::GetInstance().AddGameObject(bulletRaw);

            return bullet;
            });
    }

    dae::GameObject* SpawnBullet(float x, float y)
    {
        auto bullet = m_BulletPool.GetBullet();
        if (!bullet) return nullptr;

        auto* raw = bullet.get();
        // Activate bullet and set position
        auto* bulletComp = raw->GetComponent<dae::BulletComponent>();
        if (bulletComp)
            bulletComp->Activate({ x, y });

        // Usually, bullets are already in the scene; if not, add once in Initialize()

        return raw;
    }




private:
    dae::Scene* m_Scene;
    BulletPool m_BulletPool;
};


