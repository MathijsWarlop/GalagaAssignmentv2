#pragma once

#include "EnemyAIComponent.h"
#include "EnemyState.h"
#include "bezierPathState.h"

EnemyAIComponent::EnemyAIComponent(dae::GameObject* pOwner, EnemyType type)
    : dae::BaseComponent(pOwner), m_Type(type)
{
    glm::vec2 startPos = pOwner->GetPosition();
    glm::vec2 formationPos = startPos + glm::vec2{ 0.0f, 150.0f }; 
}



void EnemyAIComponent::Update(float deltaTime)
{
    if (m_pNextState)
    {
        if (m_pCurrentState)
        {
            //  m_pCurrentState->Exit(*this);
        }

        m_pCurrentState = std::move(m_pNextState);
        m_pCurrentState->Enter(*this);
    }

    if (m_pCurrentState)
    {
        m_pCurrentState->Update(*this, deltaTime);
    }
}


void EnemyAIComponent::ChangeState(std::unique_ptr<EnemyState> newState)
{
    m_pNextState = std::move(newState);
}





void EnemyAIComponent::StartBezierEntry(std::shared_ptr<BezierPath> path, float duration, float offset, glm::vec2 target)
{
    ChangeState(std::make_unique<BezierPathState>(path, duration, offset, target));
}


