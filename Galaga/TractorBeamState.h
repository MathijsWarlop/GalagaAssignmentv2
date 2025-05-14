#pragma once

#include "EnemyState.h"
#include "EnemyAIComponent.h"
#include "HoveringState.h"
#include "SceneManager.h"
#include "Scene.h" 
#include <cmath>

class TractorBeamState : public EnemyState
{
public:
    // Constructor to initialize the tractor beam state with formation position and duration
    TractorBeamState(glm::vec2 formationPos, float duration = 5.0f)
        : m_TargetFormation(formationPos), m_ActiveTime(0.0f), m_Duration(duration), m_BeamActive(false)
    {
    }

    // Called when the state is entered
    void Enter(EnemyAIComponent& enemy) override
    {
        m_ActiveTime = 0.0f;
        m_StartPos = enemy.GetGameObject()->GetPosition();
        m_BeamActive = false;

    }


    void Update(EnemyAIComponent& enemy, float deltaTime) override
    {
        if (!enemy.GetGameObject() || enemy.GetGameObject()->IsMarkedForDeletion()) return;
        m_ActiveTime += deltaTime;

        auto go = enemy.GetGameObject();


        float t = glm::clamp(m_ActiveTime / (m_Duration / 2.0f), 0.0f, 1.0f);
        float curve = sinf(t * PI);

        glm::vec2 pos = go->GetPosition();
        pos.y = m_StartPos.y + curve * 100.0f;
        go->SetPosition(pos.x, pos.y);

        
        if (!m_BeamActive && m_ActiveTime > m_Duration * 0.25f)
        {
            m_BeamActive = true;
        
        }

        if (m_BeamActive)
        {
            auto player = dae::SceneManager::GetInstance().GetActiveScene()->GetPlayer();
            if (player)
            {
                glm::vec2 playerPos = player->GetPosition();
                if (abs(playerPos.x - pos.x) < 16.0f && abs(playerPos.y - (pos.y + 32.0f)) < 16.0f)
                {
                   
                }
            }
        }

  
       // if (m_ActiveTime >= m_Duration)
       // {
       //     go->SetPosition(m_TargetFormation.x, m_TargetFormation.y);
       //     enemy.ChangeState(std::make_unique<HoveringState>());
       // }
    }

private:
    glm::vec2 m_StartPos{};       
    glm::vec2 m_TargetFormation{}; 

    float m_ActiveTime{}; 
    float m_Duration{};   
    bool m_BeamActive{};  
    const float PI = 3.14159265359f; 
};
