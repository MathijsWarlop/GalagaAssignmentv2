#pragma once
#include "BulletComponent.h"
#include "commands.h"
#include "SceneManager.h" 
#include "Scene.h"  
#include "ObjectTag.h"
#include "CollisionSystem.h"

void ShootCommand::Execute()
{
    auto bullet = std::make_shared<dae::GameObject>();
    bullet->SetTexture("goodMissile.png");

    if (!m_Ship) {
        std::cerr << "Error: m_Ship is null!" << std::endl;
        return;
    }

    const auto pos = m_Ship->GetPosition();
    bullet->SetPosition(pos.x, pos.y - 10.f);

    bullet->AddComponent<dae::BulletComponent>(-300.f);
    bullet->AddComponent<ColliderComponent>(8.f, 16.f, 13.f,4.f); // Moves collider 4 units to the right
    bullet->SetTag(ObjectTag::Bullet);                  // Set tag

    // Register bullet for collision
    CollisionSystem::GetInstance().AddGameObject(bullet.get());

    dae::SceneManager::GetInstance().GetActiveScene()->Add(bullet);

    auto& soundSystem = service_locator::get_sound_system();
    soundSystem.play(1, 1.f);
}