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

    const auto pos = enemy.GetGameObject()->GetPosition();
    m_StartX = pos.x;
    m_StartY = pos.y;
}

void BeeAttackState::Update(EnemyAIComponent& enemy, float deltaTime)
{
    m_ElapsedTime += deltaTime;

    auto* obj = enemy.GetGameObject();
    //if (!obj || obj->IsMarkedForDeletion()) return;

    // Movement: sinusoidal path downward
    constexpr float frequency = 5.0f;
    constexpr float amplitude = 50.0f;
    constexpr float ySpeed = 100.0f;

    const float x = m_StartX + std::sin(m_ElapsedTime * frequency) * amplitude;
    const float y = m_StartY + m_ElapsedTime * ySpeed;
    obj->SetPosition(x, y);

    // Shoot at 0.3 seconds in
    if (!m_HasFired && m_ElapsedTime >= 0.3f) {
        m_HasFired = true;
        FireAtPlayer(enemy);
    }

    // Transition back to hovering
    if (m_ElapsedTime >= m_AttackDuration) {
        enemy.ChangeState(std::make_unique<HoveringState>(enemy.GetFormationTarget(), 1.5f));
    }
}

void BeeAttackState::FireAtPlayer(EnemyAIComponent& enemy)
{

    auto scene = dae::SceneManager::GetInstance().GetActiveScene();
    if (!scene) return;

    auto playerPtr = scene->GetPlayer();
    if (!playerPtr) return;

    const auto beePos = enemy.GetGameObject()->GetPosition();
    const auto playerPos = playerPtr->GetPosition();

    // Direction vector toward player
    float dx = playerPos.x - beePos.x;
    float dy = playerPos.y - beePos.y;
    float length = std::sqrt(dx * dx + dy * dy);
    if (length == 0.f) return;

    dx /= length;
    dy /= length;


    for (int i = 0; i < 2; ++i)
    {
        auto bullet = std::make_unique<dae::GameObject>();
        bullet->SetTexture("badMissile.png");

        float offset = (i == 0) ? -10.f : 10.f;
        bullet->SetPosition(beePos.x + offset, beePos.y + 5.f);

        bullet->AddComponent<dae::EnemyBulletComponent>(dx, dy, 200.f);
        bullet->AddComponent<ColliderComponent>(8.f, 16.f, 13.f, 4.f);
        bullet->SetTag(ObjectTag::EnemyBullet);

        CollisionSystem::GetInstance().AddGameObject(bullet.get());
        scene->Add(std::move(bullet));
    }


    //auto& soundSystem = service_locator::get_sound_system();
    //soundSystem.play(2, 1.f); // Enemy fire sound
}
