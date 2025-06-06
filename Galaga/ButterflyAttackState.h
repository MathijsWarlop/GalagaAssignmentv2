#pragma once
#include "EnemyState.h"
#include <memory>

class BezierPath;

class ButterflyAttackState : public EnemyState
{
public:
    ButterflyAttackState(float duration);

    void Enter(EnemyAIComponent& enemy) override;
    void Update(EnemyAIComponent& enemy, float deltaTime) override;

private:
    std::shared_ptr<BezierPath> m_Path;
    float m_AttackDuration;
    float m_Time;
};
