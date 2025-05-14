#pragma once
#include "BaseComponent.h"

namespace dae
{
    class ScrollingBackgroundComponent final : public BaseComponent
    {
    public:
        ScrollingBackgroundComponent(GameObject* pOwner, float scrollSpeed, float textureHeight);
        void Update(float deltaTime);

    private:
        float m_ScrollSpeed;
        float m_TextureHeight;
        float m_CurrentOffset = 0.0f;
    };

}
