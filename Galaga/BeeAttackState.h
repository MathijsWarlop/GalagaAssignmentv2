#pragma once
#include "EnemyState.h"

class HoveringState;

class BeeAttackState : public EnemyState
{
public:
    explicit BeeAttackState(float attackDuration);

    void Enter(EnemyAIComponent& enemy) override;
    void Update(EnemyAIComponent& enemy, float deltaTime) override;

private:
    float m_AttackDuration{};
    float m_ElapsedTime{};
    float m_StartX{};
    float m_StartY{};
    bool m_HasFired = false;

    void FireAtPlayer(EnemyAIComponent& enemy);
};
