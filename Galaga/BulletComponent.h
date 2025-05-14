#pragma once
#include "BaseComponent.h"
#include "GameObject.h"

namespace dae {
    class BulletComponent final : public BaseComponent {
    public:
        BulletComponent(dae::GameObject* owner, float speedY)
            : BaseComponent(owner), m_SpeedY(speedY) {
        }

        void Update(float deltaTime) override {
            auto pos = GetOwner()->GetPosition();
            float newY = pos.y + m_SpeedY * deltaTime;
            GetOwner()->SetPosition(pos.x, newY);

            if (newY < -10) {
                GetOwner()->MarkForDeletion(); // Mark for deletion if off-screen
            }
        }

    private:
        float m_SpeedY;
    };
}
