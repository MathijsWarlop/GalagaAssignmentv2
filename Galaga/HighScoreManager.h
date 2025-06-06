#pragma once
#include <string>
#include <vector>
#include <fstream>
#include <algorithm>

struct HighscoreEntry {
    std::string initials;
    int score;
    float accuracy;
};

class HighscoreManager
{
public:
    void Load();
    void Save();
    void AddHighscore(const HighscoreEntry& entry);
    const std::vector<HighscoreEntry>& GetHighscores() const
    {
        return m_Highscores;
    }


private:
    std::vector<HighscoreEntry> m_Highscores;
    const std::string m_FilePath = "highscores.txt";
    const size_t m_MaxEntries = 5;
};


