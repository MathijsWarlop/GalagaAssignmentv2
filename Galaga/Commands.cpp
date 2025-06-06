#pragma once

#include "BulletComponent.h"
#include "commands.h"
#include "SceneManager.h" 
#include "Scene.h"  
#include "ObjectTag.h"
#include "CollisionSystem.h"
#include "BulletStatsHolderComponent.h"

void ShootCommand::Execute()
{
    if (!m_Ship) {
        std::cerr << "Error: m_Ship is null!" << std::endl;
        return;
    }

    // Limit bullet count
    if (s_ActiveBullets >= MAX_BULLETS)
        return;

    // Create bullet
    auto bulletUnique = std::make_unique<dae::GameObject>();
    bulletUnique->SetTexture("goodMissile.png");

    const auto pos = m_Ship->GetPosition();
    bulletUnique->SetPosition(pos.x, pos.y - 10.f);

    auto* statsHolder = m_Ship->GetComponent<BulletStatsHolderComponent>();
    auto* bulletComp = bulletUnique->AddComponent<dae::BulletComponent>(-300.f, statsHolder);
    bulletComp->SetDestroyCallback(ShootCommand::OnBulletDestroyed); // decrement counter

    bulletUnique->AddComponent<ColliderComponent>(8.f, 16.f, 13.f, 4.f);
    bulletUnique->SetTag(ObjectTag::Bullet);

    CollisionSystem::GetInstance().AddGameObject(bulletUnique.get());
    dae::SceneManager::GetInstance().GetActiveScene()->Add(std::move(bulletUnique));

    if (statsHolder)
        statsHolder->GetStatsManager().BulletFired();

    ++s_ActiveBullets; // increment counter

    auto& soundSystem = service_locator::get_sound_system();
    soundSystem.play(1, 1.f);
}

