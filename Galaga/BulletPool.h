#pragma once
#include "GameObject.h"
#include <vector>
#include <memory>
#include <functional>

class BulletPool {
public:
    BulletPool(size_t maxBullets)
        : m_MaxBullets(maxBullets) {
        m_Bullets.reserve(maxBullets);
        m_BulletActiveFlags.reserve(maxBullets);
    }

    void Initialize(const std::function<std::unique_ptr<dae::GameObject>()>& createBulletFn) {
        for (size_t i = 0; i < m_MaxBullets; ++i) {
            auto bullet = createBulletFn();
            m_Bullets.push_back(std::move(bullet));
            m_BulletActiveFlags.push_back(false);
        }
    }

    std::unique_ptr<dae::GameObject> GetBullet() {
        for (size_t i = 0; i < m_Bullets.size(); ++i) {
            if (!m_BulletActiveFlags[i] && m_Bullets[i]) {
                m_BulletActiveFlags[i] = true;
                return std::move(m_Bullets[i]);
            }
        }
        return nullptr;
    }

    void ReturnBullet(std::unique_ptr<dae::GameObject> bullet) {
        for (size_t i = 0; i < m_Bullets.size(); ++i) {
            if (!m_Bullets[i]) {
                m_Bullets[i] = std::move(bullet);
                m_BulletActiveFlags[i] = false;
                return;
            }
        }
    }

private:
    std::vector<std::unique_ptr<dae::GameObject>> m_Bullets;
    std::vector<bool> m_BulletActiveFlags;
    size_t m_MaxBullets;
};


