#include "ButterflyAttackState.h"
#include "EnemyAIComponent.h"
#include "HoveringState.h"
#include "BezierPath.h"
#include "BezierCurve.h"

ButterflyAttackState::ButterflyAttackState(float duration)
    : m_AttackDuration(duration), m_Time(0.0f)
{
}

void ButterflyAttackState::Enter(EnemyAIComponent& enemy)
{
    m_Time = 0.0f;

    auto* obj = enemy.GetGameObject();
    if (!obj) return;

    auto startPos = obj->GetPosition();
    glm::vec2 P0 = startPos;

    // Define control points relative to P0 for a nice swooping dive
    glm::vec2 P1 = P0 + glm::vec2(100, 150);  // curve right and down
    glm::vec2 P2 = P0 + glm::vec2(-100, 300); // curve left and further down
    glm::vec2 P3 = P0 + glm::vec2(0, 400);    // end below starting point

    m_Path = std::make_shared<BezierPath>();
    m_Path->AddCurve(BezierCurve(P0, P1, P2, P3));
}

void ButterflyAttackState::Update(EnemyAIComponent& enemy, float deltaTime)
{
    m_Time += deltaTime;
    auto* obj = enemy.GetGameObject();
    //if (!obj || obj->IsMarkedForDeletion()) return;

    float t = m_Time / m_AttackDuration;
    if (t > 1.0f) t = 1.0f;

    glm::vec2 pos = m_Path->GetPoint(t);
    obj->SetPosition(pos.x, pos.y);

    if (m_Time >= m_AttackDuration)
    {
        enemy.ChangeState(std::make_unique<HoveringState>(enemy.GetFormationTarget(), 1.5f));
    }
}
