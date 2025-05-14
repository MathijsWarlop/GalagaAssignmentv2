#pragma once

#include <vector>
#include <memory>
#include "GameObject.h"
#include "Scene.h"
#include "EnemyAIComponent.h"
#include "SpriteSheetComponent.h"
#include "ColliderComponent.h"
#include "HealthComponent.h"
#include "CollisionSystem.h"
#include "TractorBeamState.h"
#include "WaveData.h"

class WaveManager
{
public:
    // Initializes the wave manager and starts the first wave
    void Initialize(dae::Scene& scene);

    // Spawns a wave of enemies
    void SpawnWave(int waveNumber);


private:
    // Helper method to get the formation position of enemies based on index and columns
    glm::vec2 GetFormationPosition(int index, int columns);

    // List of surviving enemies in the current wave
    std::vector<std::shared_ptr<dae::GameObject>> m_SurvivingEnemies;
};
