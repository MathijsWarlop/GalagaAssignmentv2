#include "HighScoreManager.h"
// Simple Load implementation
#include <iostream> 

void HighscoreManager::Load()
{
    m_Highscores.clear();
    std::ifstream file(m_FilePath);
    if (!file) return;

    std::string initials;
    int score;
    float accuracy;
    while (file >> initials >> score >> accuracy) {
        m_Highscores.push_back({ initials, score, accuracy });
        std::cout << "Loaded highscore: " << initials << " - " << score << " (" << accuracy << "%)\n";
    }
}


// Save implementation
void HighscoreManager::Save()
{
    std::ofstream file(m_FilePath, std::ios::trunc);
    for (const auto& entry : m_Highscores) {
        file << entry.initials << " " << entry.score << " " << entry.accuracy << "\n";
    }
}

// Add and sort
void HighscoreManager::AddHighscore(const HighscoreEntry& entry)
{
    m_Highscores.push_back(entry);
    std::sort(m_Highscores.begin(), m_Highscores.end(),
        [](const auto& a, const auto& b) { return a.score > b.score; });

    if (m_Highscores.size() > m_MaxEntries)
        m_Highscores.resize(m_MaxEntries);
}

