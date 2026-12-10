#include "PlayerBeamAttackComponent.h"
#include "VisualEffectManager.h"
#include "CollisionSystem.h"
#include "ColliderComponent.h"
#include "SpriteSheetComponent.h"


void PlayerBeamAttackComponent::StartBeamAttack(const glm::vec2& targetPosition)
{
    auto* obj = GetOwner();
    if (!obj) return;

    m_TargetPosition = glm::vec2(targetPosition.x, targetPosition.y - 120.0f); 
    m_InitialPosition = obj->GetPosition();

    m_ElapsedTime = 0.0f;
    m_IsActive = true;
    m_BeamStarted = false;
}

void PlayerBeamAttackComponent::Update(float deltaTime)
{

    if (m_IsReturning)
    {
        auto* obj = GetOwner();
        if (!obj) return;

        glm::vec2 currentPos = obj->GetPosition();
        glm::vec2 direction = m_ReturnTarget - currentPos;
        float returnSpeed = 100.0f;

        if (glm::length(direction) > returnSpeed * deltaTime)
        {
            glm::vec2 step = glm::normalize(direction) * returnSpeed * deltaTime;
            obj->SetPosition(currentPos.x + step.x, currentPos.y + step.y);

        }
        else
        {
            obj->SetPosition(m_ReturnTarget.x, 100.0f);
            m_IsReturning = false;
        }

        return; 
    }

    if (!m_IsActive) return;
    //std::cout << "update";
    auto* obj = GetOwner();
    if (!obj) return;

    // Move slowly toward target position
    glm::vec2 currentPos = obj->GetPosition();
    glm::vec2 direction = m_TargetPosition - currentPos;
    float speed = 100.0f;

    if (glm::length(direction) > speed * deltaTime)
    {
        glm::vec2 step = glm::normalize(direction) * speed * deltaTime;
        obj->SetPosition(currentPos.x + step.x, currentPos.y + step.y);
    }
    else
    {
        obj->SetPosition(m_TargetPosition.x, m_TargetPosition.y);

        if (!m_BeamStarted)
        {
            // Start beam effect
            m_BeamEffect = VisualEffectManager::Get().PlayBeamEffect(obj->GetPosition());
            if (m_BeamEffect)
            {
                m_BeamEffect->SetTag(ObjectTag::Beam);
                auto* collider = m_BeamEffect->AddComponent<ColliderComponent>(50.f, 80.f, 0.f, 0.f);
                if (collider)
                {
                    collider->SetSize(75, 0);
                    collider->SetOffset(0, 0);

                    CollisionSystem::GetInstance().AddGameObject(m_BeamEffect);
                }
            }

            m_BeamStarted = true;
        }
    }

    if (m_BeamStarted)
    {
        m_ElapsedTime += deltaTime;

        // the beam has self-destructed by now, so stop touching it
        if (m_ElapsedTime >= VisualEffectManager::BeamEffectLifetime)
            m_BeamEffect = nullptr;

        if (m_ElapsedTime >= m_AttackDuration)
        {
            EndBeamAttack();
        }
        else
        {
            TriggerBeamEffect();
        }
    }
}

void PlayerBeamAttackComponent::TriggerBeamEffect()
{
    if (!m_BeamEffect) return;

    auto* anim = m_BeamEffect->GetComponent<dae::SpriteSheetComponent>();
    auto* collider = m_BeamEffect->GetComponent<ColliderComponent>();
    if (!anim || !collider) return;

    int frame = anim->GetCurrentFrame();
    int total = anim->GetTotalFrames();

    float progress = frame / static_cast<float>(total);
    float maxHeight = 120.0f;
    collider->SetSize(75.0f, maxHeight * progress);
}

void PlayerBeamAttackComponent::EndBeamAttack()
{
    m_IsActive = false;

    // Start returning to original Y position
    auto* obj = GetOwner();
    if (!obj) return;

    glm::vec2 currentPos = obj->GetPosition();
    m_ReturnTarget = glm::vec2(currentPos.x, 100.0); 
    m_IsReturning = true;
}

