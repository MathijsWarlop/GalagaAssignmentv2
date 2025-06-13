#pragma once
#include "BeeAttackState.h"
#include "EnemyAIComponent.h"
#include "HoveringState.h"
#include "EnemyBulletComponent.h"
#include "ColliderComponent.h"
#include "SceneManager.h"
#include "Scene.h"
#include "CollisionSystem.h"

#include <cmath>
#include <memory>

BeeAttackState::BeeAttackState(float attackDuration)
    : m_AttackDuration(attackDuration)
{
}

void BeeAttackState::Enter(EnemyAIComponent& enemy)
{
    m_ElapsedTime = 0.0f;
    m_HasFired = false;

    if (auto* obj = enemy.GetGameObject())
    {
        const auto pos = obj->GetPosition();
        m_StartX = pos.x;
        m_StartY = pos.y;
    }
}

void BeeAttackState::Update(EnemyAIComponent& enemy, float deltaTime)
{
    auto* obj = enemy.GetGameObject();
    if (!obj || obj->IsMarkedForDeletion())
        return;

    m_ElapsedTime += deltaTime;

    // Movement using sine wave
    constexpr float frequency = 5.0f;
    constexpr float amplitude = 50.0f;
    constexpr float ySpeed = 100.0f;

    const float x = m_StartX + std::sin(m_ElapsedTime * frequency) * amplitude;
    const float y = m_StartY + m_ElapsedTime * ySpeed;

    obj->SetPosition(x, y);

    // Shooting logic
    if (!m_HasFired && m_ElapsedTime >= 0.3f)
    {
        m_HasFired = true;
        FireAtPlayer(enemy);
    }

    // State transition
    if (m_ElapsedTime >= m_AttackDuration)
    {
        enemy.ChangeState(std::make_unique<HoveringState>(enemy.GetFormationTarget(), 1.5f));
    }
}

void BeeAttackState::FireAtPlayer(EnemyAIComponent& enemy)
{
    auto* enemyObj = enemy.GetGameObject();
    if (!enemyObj || enemyObj->IsMarkedForDeletion())
        return;

    auto* scene = dae::SceneManager::GetInstance().GetActiveScene();
    if (!scene)
        return;

    auto* player = scene->GetPlayer();
    if (!player || player->IsMarkedForDeletion())
        return;

    const glm::vec3 beePos = enemyObj->GetPosition();
    const glm::vec3 playerPos = player->GetPosition();

    // Calculate direction
    glm::vec2 direction(playerPos.x - beePos.x, playerPos.y - beePos.y);
    float length = glm::length(direction);

    if (length > 0.001f)
    {
        direction /= length;
    }
    else
    {
        direction = glm::vec2(0.0f, 1.0f);
    }

    // Create bullets
    for (int i = 0; i < 2; ++i)
    {
        const float offset = (i == 0) ? -10.0f : 10.0f;

        auto bullet = std::make_unique<dae::GameObject>();
        bullet->SetPosition(beePos.x + offset, beePos.y + 8.0f);
        bullet->SetTexture("badMissile.png");
        bullet->SetTag(ObjectTag::EnemyBullet);

        // Add components
        auto* bulletComp = bullet->AddComponent<dae::EnemyBulletComponent>(
            direction.x, direction.y, 200.0f);
        auto* collider = bullet->AddComponent<ColliderComponent>(
            8.0f, 16.0f, 8.0f, 0.0f);

        if (!bulletComp || !collider)
            continue;

        // Add to scene through queue
        auto* bulletPtr = bullet.get();
        scene->AddToQueue(std::move(bullet));

        // Add to collision system
        CollisionSystem::GetInstance().AddGameObject(bulletPtr);
    }
}