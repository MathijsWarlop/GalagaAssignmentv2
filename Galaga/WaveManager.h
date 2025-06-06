#pragma once
#include "GameObject.h"
#include <vector>
#include <memory>
#include "Scene.h"
#include "EnemyAIComponent.h"
#include "SpriteSheetComponent.h"
#include "ColliderComponent.h"
#include "HealthComponent.h"
#include "CollisionSystem.h"

#include "WaveData.h"
#include <filesystem>


class WaveManager
{
public:
    // Initializes the wave manager and starts the first wave
    void Initialize(dae::Scene& scene);

    // Spawns a wave of enemies
    void SpawnWave(int waveNumber);
    void Update(float deltatime);


    void LateUpdate();

	void TriggerRandomAttacks();

    glm::vec2 GetPlayerPosition() const;

    void UpdateWaveMovement(float deltaTime);

    void SkipCurrentWave()
    {
        // Mark all current enemies for deletion or clear them
        for (auto* ai : m_SpawnedEnemies)
        {
            if (ai && ai->GetOwner())
                ai->GetOwner()->MarkForDeletion();
        }

        m_SpawnedEnemies.clear();

        // Increase wave index and spawn next wave immediately
        ++m_CurrentWaveIndex;
        SpawnWave(m_CurrentWaveIndex);
    }



private:
    // Helper method to get the formation position of enemies based on index and columns
    glm::vec2 GetFormationPosition(int index, int columns);

    // List of surviving enemies in the current wave
    std::vector<std::shared_ptr<dae::GameObject>> m_SurvivingEnemies;
    std::vector<EnemyAIComponent*> m_SpawnedEnemies;

    float m_AttackTimer = 0.0f;
    float m_AttackInterval = 3.0f; // attack every 3 seconds
    int m_MaxAttackers = 2;

    std::filesystem::path m_FilePath;

    int m_CurrentWaveIndex{ 0 };

    float m_WaveMoveTimer = 0.0f;
    float m_WaveMoveDirection = 1.0f; // 1 for right, -1 for left
    float m_WaveMoveSpeed = 30.0f;    // Pixels per second
    float m_WaveMoveRange = 100.0f;   // Max offset from original
    float m_CurrentWaveOffset = 0.0f;


};
