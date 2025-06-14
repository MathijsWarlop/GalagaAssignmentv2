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
    void Initialize(dae::Scene& scene);
    void SpawnWave(int waveNumber);
    void Update(float deltaTime);
    void LateUpdate();
    void TriggerRandomAttacks();
    glm::vec2 GetPlayerPosition() const;

    void SkipCurrentWave()
    {
        ClearCurrentWave();
        m_CurrentWaveIndex++;
        SpawnWave(m_CurrentWaveIndex);
    }

private:
    void ClearCurrentWave()
    {
        for (auto* enemy : m_SpawnedEnemyObjects) {
            if (enemy) {
                enemy->MarkForDeletion();
            }
        }
        m_SpawnedEnemyObjects.clear();
    }

    void ResetToFirstWave()
    {
        ClearCurrentWave();
        m_CurrentWaveIndex = 0;
        SpawnWave(m_CurrentWaveIndex);
    }

    glm::vec2 GetFormationPosition(int index, int columns);
    EnemyAIComponent* GetEnemyAI(dae::GameObject* enemy) const;

    std::vector<dae::GameObject*> m_SpawnedEnemyObjects;
    float m_AttackTimer = 0.0f;
    float m_AttackInterval = 3.0f;
    int m_MaxAttackers = 2;
    std::filesystem::path m_FilePath;
    int m_CurrentWaveIndex = 0;
    int m_TotalWaves = 0; 
    float m_WaveMoveTimer = 0.0f;
    float m_WaveMoveDirection = 1.0f;
    float m_WaveMoveSpeed = 30.0f;
    float m_WaveMoveRange = 100.0f;
    float m_CurrentWaveOffset = 0.0f;
};