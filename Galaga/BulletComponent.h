#pragma once
#include "BaseComponent.h"
#include "GameObject.h"
#include <functional>
#include "BulletStatsHolderComponent.h"
namespace dae {
    class BulletComponent final : public BaseComponent {
    public:
        // Add default nullptr for statsHolder
        BulletComponent(dae::GameObject* owner, float speedY, BulletStatsHolderComponent* statsHolder = nullptr)
            : BaseComponent(owner), m_SpeedY(speedY), m_StatsHolder(statsHolder) {
        }

        void Update(float deltaTime) override {

            auto pos = GetOwner()->GetPosition();
            float newY = pos.y + m_SpeedY * deltaTime;
            GetOwner()->SetPosition(pos.x, newY);

            // If bullet goes off screen, mark it for deletion and trigger callback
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

        // Setter for the destroy callback
        void SetDestroyCallback(const std::function<void()>& callback) {
            m_DestroyCallback = callback;
        }

        // Getter for the destroy callback
        std::function<void()> GetDestroyCallback() const {
            return m_DestroyCallback;
        }

        // Optional setter for the stats holder, in case you want to set it later
        void SetStatsHolder(BulletStatsHolderComponent* statsHolder) {
            m_StatsHolder = statsHolder;
        }

    private:
        float m_SpeedY;
        std::function<void()> m_DestroyCallback;
        BulletStatsHolderComponent* m_StatsHolder = nullptr;
    };
}
