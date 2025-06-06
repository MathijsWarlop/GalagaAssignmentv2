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
    // Constructor to initialize attack duration and target position
    BossAttackState(float duration, const glm::vec2& targetPosition);

    // Enter the state and perform initial actions (e.g., position the boss)
    void Enter(EnemyAIComponent& enemy) override;

    // Update the state (e.g., handle movement and beam attack)
    void Update(EnemyAIComponent& enemy, float deltaTime) override;

    

private:
    // Start the beam attack (called when the boss reaches the target position)
    void StartBeamAttack(EnemyAIComponent& enemy);

    // Trigger the beam attack effect (can involve animations or visual effects)
    void TriggerBeamAttack(dae::GameObject* obj);

    

private:


    float m_AttackDuration;      // Total duration of the attack
    float m_Time;                // Time elapsed during the attack
    glm::vec2 m_TargetPosition; // Position where the boss will move to in front of the player
    bool m_IsInBeamAttack;      // Flag to indicate if the beam attack has started

    float m_BeamAttackTimer = 0.0f; // Timer for the beam attack duration

    std::shared_ptr<dae::GameObject> m_BeamEffect;
};