#pragma once

#include "BaseComponent.h"          // Include the right base class header
#include "GameObject.h"
#include "VisualEffectManager.h"
#include "CollisionSystem.h"
#include "ColliderComponent.h"
#include "SpriteSheetComponent.h"
#include <memory>


class PlayerBeamAttackComponent : public dae::BaseComponent
{
public:
    // Constructor passes owner to base class
    PlayerBeamAttackComponent(dae::GameObject* owner, float duration = 3.5f)
        : dae::BaseComponent(owner)
        , m_AttackDuration(duration)
        , m_ElapsedTime(0.0f)
        , m_IsActive(false)
        , m_BeamStarted(false)
    {
    }

    // Starts the beam attack moving toward targetPosition (e.g., player position)
    void StartBeamAttack(const glm::vec2& targetPosition);

    // Call this every frame from Update with deltaTime
    void Update(float deltaTime) override;

    // Returns whether beam attack is active
    bool IsActive() const { return m_IsActive; }

private:
    void TriggerBeamEffect();
    void EndBeamAttack();

    float m_AttackDuration;
    float m_ElapsedTime;

    bool m_IsActive;
    bool m_BeamStarted;

    glm::vec2 m_TargetPosition;
    glm::vec2 m_InitialPosition;

    std::shared_ptr<dae::GameObject> m_BeamEffect;

    glm::vec2 m_ReturnTarget{};
    bool m_IsReturning = false;

};
