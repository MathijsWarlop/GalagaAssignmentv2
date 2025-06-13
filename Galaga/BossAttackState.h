#include <memory>
#include "EnemyState.h"
#include "EnemyAIComponent.h"
#include "HoveringState.h"
#include "GameObject.h" 

class EnemyState;
class EnemyAIComponent;

class BossAttackState : public EnemyState
{
public:
    BossAttackState(float duration, const glm::vec2& targetPosition);

    void Enter(EnemyAIComponent& enemy) override;

    void Update(EnemyAIComponent& enemy, float deltaTime) override;

    

private:
    void StartBeamAttack(EnemyAIComponent& enemy);

    void TriggerBeamAttack(dae::GameObject* obj);

    

private:


    float m_AttackDuration;     
    float m_Time;               
    glm::vec2 m_TargetPosition; 
    bool m_IsInBeamAttack;      

    float m_BeamAttackTimer = 0.0f;

    dae::GameObject* m_BeamEffect = nullptr;
};