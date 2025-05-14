#include "BeeAttackState.h"
#include "EnemyAIComponent.h"
#include "HoveringState.h"
#include <cmath>

BeeAttackState::BeeAttackState(float duration)
    : m_AttackDuration(duration), m_Time(0.0f)
{
}

void BeeAttackState::Enter(EnemyAIComponent& enemy)
{
    m_Time = 0.0f;
    auto pos = enemy.GetGameObject()->GetPosition();

    // Debugging: Check the initial position
    //std::cout << "Initial Position (Enter): (" << pos.x << ", " << pos.y << ")\n";

    m_StartX = pos.x;
    m_StartY = pos.y;
}


void BeeAttackState::Update(EnemyAIComponent& enemy, float deltaTime)
{
    m_Time += deltaTime;
    auto* obj = enemy.GetGameObject();
    if (!obj) return;


    float frequency = 5.0f;
    float amplitude = 50.0f;
    float ySpeed = 40.0f; 

    float x = m_StartX + std::sin(m_Time * frequency) * amplitude;
    float y = m_StartY + m_Time * ySpeed; 


    obj->SetPosition(x, y);

    if (m_Time >= m_AttackDuration)
    {

         enemy.ChangeState(std::make_unique<HoveringState>(enemy.GetFormationTarget(), 1.5f));
         return; // extra safety
    }
}


