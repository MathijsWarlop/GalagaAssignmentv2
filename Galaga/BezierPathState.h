#pragma once
#include "EnemyAIComponent.h"
#include "BezierPath.h"
#include "HoveringState.h"
#include <memory>
  

class BezierPathState : public EnemyState
{
public:
    BezierPathState(std::shared_ptr<BezierPath> path, float duration, float timeOffset, glm::vec2 target)
        : m_Path(std::move(path)), m_Duration(duration), m_TimeOffset(timeOffset), m_TargetPos(target)
    {
    }

    void Enter(EnemyAIComponent& ) override
    {
        
        //m_Time = -m_TimeOffset; // Start with offset to follow the leader
    }

    void Update(EnemyAIComponent& enemy, float deltaTime) override
    {
        if (!enemy.GetGameObject()) return;

        m_Time += deltaTime;
        if (m_Time < 0.0f) return;

        // Move along the Bezier path
        float t = glm::clamp((m_Time - m_TimeOffset) / m_Duration, 0.0f, 1.0f); 
        glm::vec2 pathPos = m_Path->GetPoint(t);

        enemy.GetGameObject()->SetPosition(pathPos.x, pathPos.y);

        if (t >= 1.0f)
        {

            enemy.GetGameObject()->SetPosition(pathPos.x, pathPos.y);

            if (enemy.m_HoverY == 0.0f) 
            {
                enemy.m_HoverY = m_TargetPos.y;

				//std::cout << "Transitioning to Hovering State" << std::endl;
                enemy.ChangeState(std::make_unique<HoveringState>(m_TargetPos, 4.0f)); // Adjust to slower duration
				return; // extra safety
            }
        }
    }

private:
    std::shared_ptr<BezierPath> m_Path;
    float m_Duration{};        // Duration for Bezier path movement
    float m_Time{};            // Time tracking
    float m_TimeOffset{};      // Time offset for movement delay
    glm::vec2 m_TargetPos{};  // Target hover position (formation target)
};
