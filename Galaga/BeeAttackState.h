#pragma once
#include "EnemyState.h"

class HoveringState;

class BeeAttackState : public EnemyState
{
public:
    BeeAttackState(float duration);

    void Enter(EnemyAIComponent& enemy) override;
    void Update(EnemyAIComponent& enemy, float deltaTime) override;

private:
    float m_AttackDuration;
    float m_Time;
    float m_StartX;
    float m_StartY;
};
