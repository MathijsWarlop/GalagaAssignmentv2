#include "WaveManager.h"
#include "Formation.h"
#include "BezierPath.h"

#include "json.hpp"

#include <fstream>
#include <iostream>

void WaveManager::Initialize(dae::Scene& scene)
{
    // First wave at start
    scene; //to avoid the warning, romove this line later
    SpawnWave(0);
}

void WaveManager::SpawnWave(int waveNumber)
{
    // Load the wave data from the level file
    nlohmann::json levelData;
    std::ifstream file("C:/Prog4/Github/GalagaAssignment/Data/waves.txt"); // Adjust this to match your file path
    if (!file.is_open())
    {
        std::cerr << "Failed to open level file: data/waves.txt" << std::endl;
        return;
    }
    file >> levelData;

    // Get the wave data
    const auto& waveData = levelData["waves"][waveNumber];

    // Create Bezier paths for each row in the wave
    float totalDuration = waveData["totalDuration"];

    for (const auto& row : waveData["rows"])
    {
        // Create a BezierPath for this row
        auto path = std::make_shared<BezierPath>();
        path->AddCurve(BezierCurve({ 250, -100 }, { 250, 0 }, { 350, 100 }, { 250, 200 })); // Adjust based on row data
        path->AddCurve(BezierCurve({ 250, 200 }, { 150, 300 }, { 250, 300 }, { 250, 150 }));

        Formation formation(row["enemyCount"], 1, glm::vec2(row["startingPosition"]["x"], row["startingPosition"]["y"]), 40.0f, 45.0f);

        // Spawn enemies for this row
        for (int i = 0; i < formation.GetCount(); ++i)
        {
            glm::vec2 pos = formation.GetPosition(i);
            auto enemy = std::make_shared<dae::GameObject>();
            enemy->SetPosition(pos.x, pos.y);
            enemy->SetTag(ObjectTag::Enemy);

            // Load sprite and health from row data
            auto* sprite = enemy->AddComponent<dae::SpriteSheetComponent>(row["sprite"], 16, 16, 2, 0.9f);
            sprite->SetScale(2.0f); 
            

            enemy->AddComponent<dae::HealthComponent>(row["health"]);
            enemy->AddComponent<ColliderComponent>(32.f, 32.f);

            // Setup the AI
            auto ai = enemy->AddComponent<EnemyAIComponent>();
			if (row["enemyType"] == "Bee")
				ai->SetEnemyType(EnemyType::Bee);
			else if (row["enemyType"] == "Butterfly")
				ai->SetEnemyType(EnemyType::Butterfly);
			else if (row["enemyType"] == "Boss")
				ai->SetEnemyType(EnemyType::Boss);
            ai->SetFormationTarget(pos, i); // Set the formation target for AI

            // Stagger spawn times with a small offset
            float timeOffset = i * 0.2f;
            ai->StartBezierEntry(path, totalDuration, timeOffset, pos);

            // Add to the scene and collision system
            dae::SceneManager::GetInstance().GetActiveScene()->Add(enemy);
            CollisionSystem::GetInstance().AddGameObject(enemy.get());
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

//void WaveManager::LoadLevel(const std::string& filename)
//{
//    std::ifstream file(filename);
//    if (!file.is_open())
//    {
//        std::cerr << "Failed to open level file: " << filename << std::endl;
//        return;
//    }
//
//    nlohmann::json levelData;
//    file >> levelData;
//
//    for (const auto& wave : levelData["waves"])
//    {
//        WaveData waveData;
//        waveData.totalDuration = wave["totalDuration"]; // Set total duration for the wave
//
//        // Load each row in the wave
//        for (const auto& row : wave["rows"])
//        {
//            RowData rowData;
//            rowData.enemyCount = row["enemyCount"];
//            rowData.startingPosition = glm::vec2(row["startingPosition"]["x"], row["startingPosition"]["y"]);
//            rowData.spacing = glm::vec2(row["spacing"]["x"], row["spacing"]["y"]);
//            rowData.sprite = row["sprite"];
//            rowData.health = row["health"];
//
//            waveData.rows.push_back(rowData);  // Add the row data to the wave
//        }
//
//        // Now you can spawn enemies based on `waveData`
//        // For example, you can call another function to handle spawning like `SpawnWaveFromData(waveData)`
//        SpawnWaveFromData(waveData);
//    }
//}
//void WaveManager::SpawnWaveFromData(const WaveData& waveData)
//{
//    // Example of how to spawn enemies based on waveData
//    auto path = std::make_shared<BezierPath>(); // Create a new BezierPath
//
//    // Loop through each row in the wave
//    for (const auto& row : waveData.rows)
//    {
//        for (int i = 0; i < row.enemyCount; ++i)
//        {
//            glm::vec2 position = row.startingPosition;
//            position.x += i * row.spacing.x;
//            position.y += i * row.spacing.y;
//
//            // Create the enemy object and spawn it
//            auto enemy = std::make_shared<dae::GameObject>();
//            enemy->SetPosition(position.x, position.y);
//            enemy->SetTag(ObjectTag::Enemy);
//
//            enemy->AddComponent<dae::SpriteSheetComponent>(row.sprite, 32, 32, 2, 0.9f);
//            enemy->AddComponent<dae::HealthComponent>(row.health);
//            enemy->AddComponent<ColliderComponent>(32.f, 32.f);
//
//            auto ai = enemy->AddComponent<EnemyAIComponent>();
//            ai->SetFormationTarget(position, i); // Set the formation target for AI
//
//            ai->StartBezierEntry(path, waveData.totalDuration, i * 0.2f, position);
//
//            dae::SceneManager::GetInstance().GetActiveScene()->Add(enemy);
//            CollisionSystem::GetInstance().AddGameObject(enemy.get());
//        }
//    }
//}



