#include "WaveManager.h"
#include "Formation.h"
#include "BezierPath.h"
#include "json.hpp"
#include <fstream>
#include <iostream>
#include <random>
#include "ResourceManager.h"
#include "BeeAttackState.h"
#include "ButterflyAttackState.h"
#include "BossAttackState.h"

static std::mt19937 rng(std::random_device{}());
std::uniform_real_distribution<float> dist(0.0f, 1.0f);

void WaveManager::Initialize(dae::Scene& )
{
    SpawnWave(0);
}

EnemyAIComponent* WaveManager::GetEnemyAI(dae::GameObject* enemy) const
{
    return enemy ? enemy->GetComponent<EnemyAIComponent>() : nullptr;
}

void WaveManager::UpdateWaveMovement(float )
{
    //float moveAmount = m_WaveMoveSpeed * deltaTime;
    //m_CurrentWaveOffset += moveAmount * m_WaveMoveDirection;
    //
    //if (std::abs(m_CurrentWaveOffset) >= m_WaveMoveRange)
    //{
    //    m_CurrentWaveOffset = glm::clamp(m_CurrentWaveOffset, -m_WaveMoveRange, m_WaveMoveRange);
    //    m_WaveMoveDirection *= -1.0f;
    //}
    //
    //for (auto* enemy : m_SpawnedEnemyObjects)
    //{
    //    if (!enemy || enemy->IsMarkedForDeletion()) continue;
    //
    //    auto* ai = GetEnemyAI(enemy);
    //    if (ai && ai->IsInState<HoveringState>())
    //    {
    //        HoveringState* hovering = dynamic_cast<HoveringState*>(ai->GetCurrentState());
    //        if (hovering && hovering->IsReady())
    //        {
    //            glm::vec2 originalPos = ai->GetFormationTarget();
    //            glm::vec2 offsetPos = originalPos + glm::vec2(m_CurrentWaveOffset, 0.0f);
    //            enemy->SetPosition(offsetPos.x, offsetPos.y);
    //        }
    //    }
    //}
}

void WaveManager::LateUpdate()
{
    // Clean up deleted enemies
    m_SpawnedEnemyObjects.erase(
        std::remove_if(m_SpawnedEnemyObjects.begin(), m_SpawnedEnemyObjects.end(),
            [](dae::GameObject* obj) {
                return !obj || obj->IsMarkedForDeletion();
            }),
        m_SpawnedEnemyObjects.end());

    if (m_SpawnedEnemyObjects.empty())
    {
        ++m_CurrentWaveIndex;
        SpawnWave(m_CurrentWaveIndex);
    }
}

void WaveManager::Update(float deltaTime)
{
    if (m_SpawnedEnemyObjects.empty()) return;

    m_AttackTimer += deltaTime;
    if (m_AttackTimer >= m_AttackInterval)
    {
        m_AttackTimer = 0.0f;
        TriggerRandomAttacks();
    }
}

void WaveManager::SpawnWave(int waveNumber)
{
    m_SpawnedEnemyObjects.clear();

    nlohmann::json levelData;
    std::ifstream file("../Data/waves.txt");
    if (!file.is_open())
    {
        std::cerr << "Failed to open level file: waves.txt" << std::endl;
        return;
    }

    try {
        file >> levelData;

        if (waveNumber >= static_cast<int>(levelData["waves"].size()))
        {
            std::cout << "Resetting waves!" << std::endl;
            m_CurrentWaveIndex = 0;
            return;
        }

        const auto& waveData = levelData["waves"][waveNumber];
        float totalDuration = waveData["totalDuration"];

        for (const auto& row : waveData["rows"])
        {
            auto path = std::make_shared<BezierPath>();

            if (row.contains("introCurves"))
            {
                for (const auto& curvePoints : row["introCurves"])
                {
                    if (curvePoints.contains("p0") && curvePoints.contains("p1") &&
                        curvePoints.contains("p2") && curvePoints.contains("p3"))
                    {
                        glm::vec2 p0(curvePoints["p0"]["x"], curvePoints["p0"]["y"]);
                        glm::vec2 p1(curvePoints["p1"]["x"], curvePoints["p1"]["y"]);
                        glm::vec2 p2(curvePoints["p2"]["x"], curvePoints["p2"]["y"]);
                        glm::vec2 p3(curvePoints["p3"]["x"], curvePoints["p3"]["y"]);

                        path->AddCurve(BezierCurve(p0, p1, p2, p3));
                    }
                }
            }
            else
            {
                path->AddCurve(BezierCurve({ 250, -100 }, { 250, 0 }, { 350, 100 }, { 250, 200 }));
            }

            float spacingX = row["spacing"]["x"];
            float spacingY = row["spacing"]["y"];
            Formation formation(row["enemyCount"], 1,
                glm::vec2(row["startingPosition"]["x"], row["startingPosition"]["y"]),
                spacingX, spacingY);

            for (int i = 0; i < formation.GetCount(); ++i)
            {
                glm::vec2 pos = formation.GetPosition(i);
                auto enemy = std::make_unique<dae::GameObject>();
                enemy->SetPosition(pos.x, pos.y);
                enemy->SetTag(ObjectTag::Enemy);

                auto* sprite = enemy->AddComponent<dae::SpriteSheetComponent>(
                    row["sprite"], 16, 16, 2, 0.9f);
                sprite->SetScale(2.0f);

                enemy->AddComponent<dae::HealthComponent>(row["health"]);
                enemy->AddComponent<ColliderComponent>(32.f, 32.f);

                auto* ai = enemy->AddComponent<EnemyAIComponent>();
                if (row["enemyType"] == "Bee")
                    ai->SetEnemyType(EnemyType::Bee);
                else if (row["enemyType"] == "Butterfly")
                    ai->SetEnemyType(EnemyType::Butterfly);
                else if (row["enemyType"] == "Boss")
                    ai->SetEnemyType(EnemyType::Boss);

                ai->SetFormationTarget(pos, i);
                float timeOffset = i * 0.2f;
                ai->StartBezierEntry(path, totalDuration, timeOffset, pos);

                dae::GameObject* rawEnemyPtr = enemy.get();
                m_SpawnedEnemyObjects.push_back(rawEnemyPtr);

                dae::SceneManager::GetInstance().GetActiveScene()->Add(std::move(enemy));
                CollisionSystem::GetInstance().AddGameObject(rawEnemyPtr);
            }
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Error loading wave data: " << e.what() << std::endl;
    }
}

void WaveManager::TriggerRandomAttacks()
{
    std::vector<EnemyAIComponent*> candidates;

    for (auto* enemy : m_SpawnedEnemyObjects)
    {
        if (!enemy || enemy->IsMarkedForDeletion()) continue;

        auto* ai = GetEnemyAI(enemy);
        if (!ai) continue;

        if (ai->IsInState<HoveringState>())
        {
            if (auto* hovering = dynamic_cast<HoveringState*>(ai->GetCurrentState()))
            {
                if (hovering->IsReady())
                {
                    candidates.push_back(ai);
                }
            }
        }
    }

    if (candidates.empty()) return;

    std::shuffle(candidates.begin(), candidates.end(), rng);
    int numToAttack = std::min(m_MaxAttackers, static_cast<int>(candidates.size()));
    glm::vec2 targetPosition = GetPlayerPosition();

    for (int i = 0; i < numToAttack; ++i)
    {
        auto* ai = candidates[i];
        switch (ai->GetEnemyType())
        {
        case EnemyType::Bee:
            ai->ChangeState(std::make_unique<BeeAttackState>(3.5f));
            break;
        case EnemyType::Butterfly:
            ai->ChangeState(std::make_unique<ButterflyAttackState>(2.5f));
            break;
        case EnemyType::Boss:
            if (dist(rng) < 0.3f)
                ai->ChangeState(std::make_unique<ButterflyAttackState>(2.5f));
            else
                ai->ChangeState(std::make_unique<BossAttackState>(3.5f, targetPosition));
            break;
        }
    }
}

glm::vec2 WaveManager::GetPlayerPosition() const
{
    if (auto* player = dae::SceneManager::GetInstance().GetActiveScene()->GetPlayer())
    {
        return player->GetPosition();
    }
    return glm::vec2(0.0f, 0.0f);
}

glm::vec2 WaveManager::GetFormationPosition(int index, int columns)
{
    float startX = 100.0f;
    float startY = 150.0f;
    float spacingX = 50.0f;
    float spacingY = 50.0f;

    int row = index / columns;
    int col = index % columns;
    return { startX + col * spacingX, startY + row * spacingY };
}