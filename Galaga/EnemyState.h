#pragma once
class EnemyAIComponent;

class EnemyState
{
public:
    virtual ~EnemyState() = default;
    virtual void Enter(EnemyAIComponent& enemy) = 0;
    virtual void Update(EnemyAIComponent& enemy, float deltaTime) = 0;
};
