#pragma once
#include "BaseComponent.h"
#include "GameObject.h"
#include <functional>
#include "BulletStatsHolderComponent.h"
namespace dae {
    class BulletComponent final : public BaseComponent {
    public:
        BulletComponent(dae::GameObject* owner, float speedY, BulletStatsHolderComponent* statsHolder = nullptr)
            : BaseComponent(owner), m_SpeedY(speedY), m_StatsHolder(statsHolder) {
        }

        void Update(float deltaTime) override {

            auto pos = GetOwner()->GetPosition();
            float newY = pos.y + m_SpeedY * deltaTime;
            GetOwner()->SetPosition(pos.x, newY);

            if (newY < -10)
            {
                if (m_StatsHolder)
                    m_StatsHolder->GetStatsManager().BulletMissed();
                if (m_DestroyCallback) {
                    m_DestroyCallback();
                }

                GetOwner()->MarkForDeletion();
                
            }
        }

        void SetDestroyCallback(const std::function<void()>& callback) {
            m_DestroyCallback = callback;
        }

        std::function<void()> GetDestroyCallback() const {
            return m_DestroyCallback;
        }

        void SetStatsHolder(BulletStatsHolderComponent* statsHolder) {
            m_StatsHolder = statsHolder;
        }

    private:
        float m_SpeedY;
        std::function<void()> m_DestroyCallback;
        BulletStatsHolderComponent* m_StatsHolder = nullptr;
    };
}
