#pragma once
#pragma once
#include "BaseComponent.h"
#include "GameObject.h"
#include <functional>

namespace dae {
    class EnemyBulletComponent final : public BaseComponent {
    public:
        EnemyBulletComponent(GameObject* owner, float dirX, float dirY, float speed)
            : BaseComponent(owner), m_DirectionX(dirX), m_DirectionY(dirY), m_Speed(speed) {
        }

        void Update(float deltaTime) override {
            auto pos = GetOwner()->GetPosition();
            float newX = pos.x + m_DirectionX * m_Speed * deltaTime;
            float newY = pos.y + m_DirectionY * m_Speed * deltaTime;
            GetOwner()->SetPosition(newX, newY);

            // Off-screen logic (assuming screen bounds)
            if (newX < -50 || newX > 1000 || newY < -50 || newY > 800) {
                GetOwner()->MarkForDeletion();
                if (m_DestroyCallback) {
                    m_DestroyCallback();
                }
            }
        }

        void SetDestroyCallback(const std::function<void()>& callback) {
            m_DestroyCallback = callback;
        }

        std::function<void()> GetDestroyCallback() const {
            return m_DestroyCallback;
        }

    private:
        float m_DirectionX = 0.f;
        float m_DirectionY = 1.f;
        float m_Speed = 100.f;
        std::function<void()> m_DestroyCallback;
    };
}
