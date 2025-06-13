#pragma once
#include "EnemyState.h"
#include <memory>

class BeeAttackState : public EnemyState
{
public:
    explicit BeeAttackState(float attackDuration);
    void Enter(EnemyAIComponent& enemy) override;
    void Update(EnemyAIComponent& enemy, float deltaTime) override;

private:
    void FireAtPlayer(EnemyAIComponent& enemy);

    float m_AttackDuration;
    float m_ElapsedTime = 0.0f;
    float m_StartX = 0.0f;
    float m_StartY = 0.0f;
    bool m_HasFired = false;
    bool m_IsActive = true; 
};