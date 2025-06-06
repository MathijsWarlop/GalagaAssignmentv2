#include "GameObject.h"
#include "ScrollingBackgroundComponent.h"


dae::ScrollingBackgroundComponent::ScrollingBackgroundComponent(GameObject* pOwner, float scrollSpeed, float textureHeight)
    : BaseComponent(pOwner)
    , m_ScrollSpeed(scrollSpeed)
    , m_TextureHeight(textureHeight)
{
}


void dae::ScrollingBackgroundComponent::Update(float deltaTime)
{
    m_CurrentOffset += m_ScrollSpeed * deltaTime;

    if (m_CurrentOffset > 0)
        m_CurrentOffset -= m_TextureHeight/2;

    auto pos = GetOwner()->GetPosition();
    pos.y = m_CurrentOffset;
    GetOwner()->SetPosition(pos.x, pos.y);
}
