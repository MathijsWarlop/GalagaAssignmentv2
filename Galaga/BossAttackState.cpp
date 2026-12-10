#include "GameObject.h"
#include "EnemyAIComponent.h"
#include "HoveringState.h"
#include "EnemyState.h"
#include "BossAttackState.h"
#include "VisualEffectManager.h" // Include this if you haven't already
#include "CollisionSystem.h"
#include "ColliderComponent.h"
#include "SpriteSheetComponent.h"

BossAttackState::BossAttackState(float duration, const glm::vec2& targetPosition)
    : m_AttackDuration(duration), m_Time(0.0f), m_TargetPosition(targetPosition), m_IsInBeamAttack(false), m_BeamAttackTimer(0.0f)
{
}

void BossAttackState::Enter(EnemyAIComponent& enemy)
{
    m_Time = 0.0f;
    m_BeamAttackTimer = 0.0f; // Reset beam attack timer

    auto* obj = enemy.GetGameObject();
    if (!obj) return;

    // Calculate the target position 80 units above the player
    m_TargetPosition = glm::vec2(m_TargetPosition.x, m_TargetPosition.y - 120.0f);

    // Initially set the boss's position to its current position, so it doesn't snap
    obj->SetPosition(enemy.GetGameObject()->GetPosition().x, enemy.GetGameObject()->GetPosition().y);
    m_IsInBeamAttack = false;
}

void BossAttackState::Update(EnemyAIComponent& enemy, float deltaTime)
{
    auto* obj = enemy.GetGameObject();
    if (!obj) return;

    // Move the boss slowly toward the target position
    glm::vec2 currentPos = obj->GetPosition();
    glm::vec2 direction = m_TargetPosition - currentPos;
    float speed = 100.0f; // Adjust the speed to make the movement slower

    if (glm::length(direction) > speed * deltaTime) // Check if the boss has not reached the target
    {
        // Move the boss a small step toward the target
        glm::vec2 step = glm::normalize(direction) * speed * deltaTime;
        obj->SetPosition(currentPos.x + step.x, currentPos.y + step.y);
    }
    else
    {
        // Directly set the position to the target if it's within reach
        obj->SetPosition(m_TargetPosition.x, m_TargetPosition.y);

        // Once the boss reaches the target, trigger the beam attack
        if (!m_IsInBeamAttack)
        {
            StartBeamAttack(enemy);  // Start the beam attack animation
            m_IsInBeamAttack = true;
        }
    }

    // If the boss has reached the target, handle the beam attack with a separate timer
    if (m_IsInBeamAttack)
    {
        m_BeamAttackTimer += deltaTime;
        if (m_BeamAttackTimer >= 3.0f)
        {
            enemy.ChangeState(std::make_unique<HoveringState>(enemy.GetFormationTarget(), 1.5f));
            return;
        }

        // the beam has self-destructed by now, so stop touching it
        if (m_BeamAttackTimer >= VisualEffectManager::BeamEffectLifetime)
            m_BeamEffect = nullptr;

        TriggerBeamAttack(m_BeamEffect);
    }


}

void BossAttackState::StartBeamAttack(EnemyAIComponent& enemy)
{
    auto* obj = enemy.GetGameObject();
    if (!obj) return;

    m_BeamEffect = VisualEffectManager::Get().PlayBeamEffect(obj->GetPosition());

    if (m_BeamEffect)
    {
        m_BeamEffect->SetTag(ObjectTag::Beam);
        auto* collider = m_BeamEffect->AddComponent<ColliderComponent>(50.f, 80.f, 0.f, 0.f);
        collider->SetSize(75, 0);
        collider->SetOffset(0, 0);
        CollisionSystem::GetInstance().AddGameObject(m_BeamEffect);
    }
}


void BossAttackState::TriggerBeamAttack(dae::GameObject*)
{
    if (!m_BeamEffect) return;

    auto* anim = m_BeamEffect->GetComponent<dae::SpriteSheetComponent>();
    auto* collider = m_BeamEffect->GetComponent<ColliderComponent>();
    if (!anim || !collider) return;

    int frame = anim->GetCurrentFrame();
    int total = anim->GetTotalFrames();

    

    // Scale hitbox height based on animation 
    float progress = frame / static_cast<float>(total);
    float maxHeight = 120.0f; 
    collider->SetSize(75.0f, maxHeight * progress);
}




