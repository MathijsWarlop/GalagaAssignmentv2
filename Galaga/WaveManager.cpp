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
//scene

// Put this at the top of your function (or as a static local to avoid re-seeding each call)
static std::mt19937 rng(std::random_device{}());
std::uniform_real_distribution<float> dist(0.0f, 1.0f);

float chance = dist(rng);



void WaveManager::Initialize(dae::Scene& )
{
    // First wave at start
     //to avoid the warning, romove this line later
    SpawnWave(0);
   
}

void WaveManager::UpdateWaveMovement(float deltaTime)
{
    float moveAmount = m_WaveMoveSpeed * deltaTime;
    m_CurrentWaveOffset += moveAmount * m_WaveMoveDirection;

    // Reverse direction if limits are reached
    if (std::abs(m_CurrentWaveOffset) >= m_WaveMoveRange)
    {
        m_CurrentWaveOffset = glm::clamp(m_CurrentWaveOffset, -m_WaveMoveRange, m_WaveMoveRange);
        m_WaveMoveDirection *= -1.0f;
    }

    // Apply horizontal offset to all ready-hovering enemies
    for (auto* ai : m_SpawnedEnemies)
    {
        //if (!ai || ai->GetOwner()->IsMarkedForDeletion())
          //  continue;

        if (ai->IsInState<HoveringState>())
        {
            HoveringState* hovering = dynamic_cast<HoveringState*>(ai->GetCurrentState());
            if (hovering && hovering->IsReady())
            {
                glm::vec2 originalPos = ai->GetFormationTarget(); // The fixed formation point
                glm::vec2 offsetPos = originalPos + glm::vec2(m_CurrentWaveOffset, 0.0f);
                ai->GetOwner()->SetPosition(offsetPos.x, offsetPos.y);
            }
        }
    }
}

void WaveManager::LateUpdate()
{
    m_SpawnedEnemies.erase(
        std::remove_if(m_SpawnedEnemies.begin(), m_SpawnedEnemies.end(),
            [](EnemyAIComponent* ai)
            {
                return !ai || !ai->GetOwner() || ai->GetOwner()->IsMarkedForDeletion();
            }),
        m_SpawnedEnemies.end());

    if (m_SpawnedEnemies.empty())
    {
        ++m_CurrentWaveIndex;
        SpawnWave(m_CurrentWaveIndex);

        if (m_SpawnedEnemies.empty())
        {
            // No enemies spawned, maybe reset index or pause spawning
            m_CurrentWaveIndex = 0;
            // Optionally spawn first wave again, or delay
        }
    }
}


void WaveManager::Update(float deltaTime)
{
    // Clean up dead enemies at the start
    //m_SpawnedEnemies.erase(
    //    std::remove_if(m_SpawnedEnemies.begin(), m_SpawnedEnemies.end(),
    //        [](EnemyAIComponent* ai)
    //        {
    //            return !ai || !ai->GetOwner() || ai->GetOwner()->IsMarkedForDeletion();
    //        }),
    //    m_SpawnedEnemies.end());

    if (m_SpawnedEnemies.empty())
    {
        //++m_CurrentWaveIndex;
        return;
    }

    m_AttackTimer += deltaTime;

    if (m_AttackTimer >= m_AttackInterval)
    {
        m_AttackTimer = 0.0f;
        TriggerRandomAttacks();
    }
}


void WaveManager::SpawnWave(int waveNumber)
{

    //m_SpawnedEnemies.clear();

    // Load the wave data from the level file
    nlohmann::json levelData;
    //m_FilePath = dae::ResourceManager::GetInstance().GetFilePath();
    //std::filesystem::path fullPath = m_FilePath / "waves.txt";
    //std::cout << fullPath << std::endl;
    std::ifstream file("../Data/waves.txt");
    if (!file.is_open())
    {
        std::cerr << "Failed to open level file: waves.txt" << std::endl;
        return;
    }
    file >> levelData;
    if (waveNumber >= static_cast<int>(levelData["waves"].size()))
    {
        std::cout << "resetting waves!" << std::endl;
        m_CurrentWaveIndex = 0;
        //SpawnWave(m_CurrentWaveIndex); recursive 
        return;
    }

 

    // Get the wave data
    const auto& waveData = levelData["waves"][waveNumber];

    // Create Bezier paths for each row in the wave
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
                else
                {
                    std::cerr << "Invalid curve: missing control points\n";
                }
            }
        }

        else
        {
            std::cerr << "No bezier path provided for a row. Falling back to default.\n";
            // Optional fallback curve
            path->AddCurve(BezierCurve({ 250, -100 }, { 250, 0 }, { 350, 100 }, { 250, 200 }));
        }

        float spacingX = row["spacing"]["x"];
        float spacingY = row["spacing"]["y"];
        Formation formation(row["enemyCount"], 1,
            glm::vec2(row["startingPosition"]["x"], row["startingPosition"]["y"]),
            spacingX, spacingY);


        // Spawn enemies for this row
        for (int i = 0; i < formation.GetCount(); ++i)
        {
            glm::vec2 pos = formation.GetPosition(i);

            // Create unique_ptr, since Scene owns GameObjects now
            auto enemy = std::make_unique<dae::GameObject>();
            enemy->SetPosition(pos.x, pos.y);
            enemy->SetTag(ObjectTag::Enemy);

            // Add components to the enemy
            auto* sprite = enemy->AddComponent<dae::SpriteSheetComponent>(row["sprite"], 16, 16, 2, 0.9f);
            sprite->SetScale(2.0f);

            enemy->AddComponent<dae::HealthComponent>(row["health"]);
            enemy->AddComponent<ColliderComponent>(32.f, 32.f);

            auto ai = enemy->AddComponent<EnemyAIComponent>();
            if (row["enemyType"] == "Bee")
                ai->SetEnemyType(EnemyType::Bee);
            else if (row["enemyType"] == "Butterfly")
                ai->SetEnemyType(EnemyType::Butterfly);
            else if (row["enemyType"] == "Boss")
                ai->SetEnemyType(EnemyType::Boss);
            ai->SetFormationTarget(pos, i);

            float timeOffset = i * 0.2f;
            ai->StartBezierEntry(path, totalDuration, timeOffset, pos);

            m_SpawnedEnemies.push_back(ai);  // store raw pointer to AI component


            ai->RegisterOnDestroyCallback([this](EnemyAIComponent* enemy)
                {
                    // Remove enemy from m_SpawnedEnemies safely
                    m_SpawnedEnemies.erase(
                        std::remove(m_SpawnedEnemies.begin(), m_SpawnedEnemies.end(), enemy),
                        m_SpawnedEnemies.end());
                });

            // Add enemy to scene and collision system
            // Get raw pointer first before moving unique_ptr
            dae::GameObject* rawEnemyPtr = enemy.get();

            dae::SceneManager::GetInstance().GetActiveScene()->Add(std::move(enemy));
            CollisionSystem::GetInstance().AddGameObject(rawEnemyPtr);
        }

    }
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

void WaveManager::TriggerRandomAttacks()
{
    std::cout << "Triggering random attacks!" << std::endl;
    std::vector<EnemyAIComponent*> candidates;
    for (auto* ai : m_SpawnedEnemies)
    {
        if (!ai || ai->GetOwner()->IsMarkedForDeletion())
            continue;

        if (ai->IsInState<HoveringState>())
        {
            auto* state = ai->GetCurrentState();

            //std::cout << "[DEBUG] IsInState<HoveringState> returned true.\n";
            //std::cout << "[DEBUG] typeid(*state).name() = " << typeid(*state).name() << "\n";

            if (auto* hovering = dynamic_cast<HoveringState*>(state))
            {
                //std::cout << "[DEBUG] dynamic_cast to HoveringState* succeeded.\n";

                if (hovering->IsReady())
                {
                    candidates.push_back(ai);
                }
            }
            else
            {
                std::cout << "[ERROR] dynamic_cast to HoveringState* failed.\n";
            }
        }
    }



    if (candidates.empty())
        return;

    std::shuffle(candidates.begin(), candidates.end(), std::mt19937{ std::random_device{}() });

    int numToAttack = std::min(m_MaxAttackers, static_cast<int>(candidates.size()));
    for (int i = 0; i < numToAttack; ++i)
    {
        EnemyAIComponent* ai = candidates[i];
        glm::vec2 targetPosition = GetPlayerPosition(); // Get the player's position

        switch (ai->GetEnemyType())
        {
        case EnemyType::Bee:
            ai->ChangeState(std::make_unique<BeeAttackState>(3.5f));
            break;

        case EnemyType::Butterfly:
            ai->ChangeState(std::make_unique<ButterflyAttackState>(2.5f));
            break;

        case EnemyType::Boss:
        {
            float randomChance = dist(rng);
            if (randomChance < 0.3f)
            {
                ai->ChangeState(std::make_unique<ButterflyAttackState>(2.5f));
            }
            else
            {
                ai->ChangeState(std::make_unique<BossAttackState>(3.5f, targetPosition));
            }
            break;
        }
        }
    }
}
glm::vec2 WaveManager::GetPlayerPosition() const
{
    dae::GameObject* player = dae::SceneManager::GetInstance().GetActiveScene()->GetPlayer(); // raw pointer

    if (player != nullptr)
    {
        return player->GetPosition();
    }

    return glm::vec2(0.0f, 0.0f); // erase
}








