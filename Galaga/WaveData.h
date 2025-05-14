#pragma once

#include <string>
#include <vector>

struct RowData
{
    int enemyCount;
    glm::vec2 startingPosition;
    glm::vec2 spacing;
    std::string sprite;
    int health;
};

struct WaveData
{
    float totalDuration;
    std::vector<RowData> rows;
};
