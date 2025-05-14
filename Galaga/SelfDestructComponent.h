#pragma once
#pragma once

#include "BaseComponent.h"
#include "GameObject.h"

namespace dae
{
    class SelfDestructComponent : public BaseComponent
    {
    public:
        explicit SelfDestructComponent(GameObject* owner, float lifetime)
            : BaseComponent(owner), m_Lifetime(lifetime) {
        }

        void Update(float deltaTime) override
        {
            m_ElapsedTime += deltaTime;

            if (m_ElapsedTime >= m_Lifetime)
            {
                // Mark the object for deletion after the lifetime expires
                GetOwner()->MarkForDeletion();
            }
        }

    private:
        float m_Lifetime;
        float m_ElapsedTime = 0.0f;
    };
}
