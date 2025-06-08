#include "GameObject.h"
#include "ColliderComponent.h"

#include <SDL.h>
#include "Renderer.h" 

Rect ColliderComponent::GetAABB() const {
    if (!GetOwner() || GetOwner()->IsMarkedForDeletion())
    {
        // Return a default or empty rect to avoid crashes
        return Rect{ 0, 0, 0, 0 };
    }
    
    auto pos = GetOwner()->GetPosition();
    return Rect{
        pos.x + m_OffsetX,
        pos.y + m_OffsetY,
        m_Width,
        m_Height
    };
}

void ColliderComponent::Render() const {
    if (!GetOwner() || GetOwner()->IsMarkedForDeletion())
        return; // Skip rendering

    const auto pos = GetOwner()->GetPosition();
    SDL_Rect rect;

    rect.x = static_cast<int>(pos.x + m_OffsetX);
    rect.y = static_cast<int>(pos.y + m_OffsetY);
    rect.w = static_cast<int>(m_Width);
    rect.h = static_cast<int>(m_Height);

    SDL_SetRenderDrawColor(dae::Renderer::GetInstance().GetSDLRenderer(), 255, 0, 0, 255);
    SDL_RenderDrawRect(dae::Renderer::GetInstance().GetSDLRenderer(), &rect);
}



