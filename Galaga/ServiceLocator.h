#pragma once
#include <memory>
#include "HighScoreManager.h"

class ServiceLocator
{
public:
    static void ProvideHighscoreManager(std::shared_ptr<HighscoreManager> manager)
    {
        m_HighscoreManager = manager;
    }

    static HighscoreManager& GetHighscoreManager()
    {
        if (!m_HighscoreManager)
        {
            static std::shared_ptr<HighscoreManager> defaultManager = std::make_shared<HighscoreManager>();
            m_HighscoreManager = defaultManager;
        }
        return *m_HighscoreManager;
    }

private:
    static std::shared_ptr<HighscoreManager> m_HighscoreManager;
};


