#pragma once
#include <cmath>
#include "BeeAttackState.h"

class HoveringState : public EnemyState
{
public:
    HoveringState(glm::vec2 targetPos, float hoverDuration)
        : m_TargetPos(targetPos), m_HoverDuration(hoverDuration), m_Time(0.0f), m_HasReachedTarget(false) {
    }

    void Enter(EnemyAIComponent& ) override
    {
        
        m_Time = 0.0f;
        m_HasReachedTarget = false;
       
    }

    void Update(EnemyAIComponent& enemy, float deltaTime) override
    {
        m_Time += deltaTime;

        if (m_Time < m_HoverDuration)
        {
            float t = glm::clamp(m_Time / m_HoverDuration, 0.0f, 1.0f);
            auto currentPos = enemy.GetGameObject()->GetPosition();

            glm::vec2 newPos = glm::vec2(
                currentPos.x + t * (m_TargetPos.x - currentPos.x),
                currentPos.y + t * (m_TargetPos.y - currentPos.y)
            );

            enemy.GetGameObject()->SetPosition(newPos.x, newPos.y);
        }
        else if (!m_HasReachedTarget)
        {
            m_HasReachedTarget = true;


            //if (enemy.GetEnemyType() == EnemyType::Bee)
            //{
            //    enemy.ChangeState(std::make_unique<BeeAttackState>(2.5f));
            //    return; // extra safety
            //}
        }
    }
    bool IsReady() const { return m_HasReachedTarget; }


private:
    glm::vec2 m_TargetPos;
    float m_HoverDuration;
    float m_Time;
    bool m_HasReachedTarget;
};
