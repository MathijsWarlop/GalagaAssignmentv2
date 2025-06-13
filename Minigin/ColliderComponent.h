#pragma once
#include "BaseComponent.h"
#include <iostream>  

struct Rect
{
    float x{};
    float y{};
    float width{};
    float height{};
};

class ColliderComponent : public dae::BaseComponent
{
public:
    ColliderComponent(dae::GameObject* pOwner, float width, float height, float offsetX = 0.f, float offsetY = 0.f)
        : BaseComponent(pOwner), m_Width(width), m_Height(height), m_OffsetX(offsetX), m_OffsetY(offsetY) {
    }

    void SetSize(float width, float height)
    {
        m_Width = width;
        m_Height = height;
    }
    void SetOffset(float offsetX, float offsetY)
    {
        m_OffsetX = offsetX;
        m_OffsetY = offsetY;
    }

    ColliderComponent(const ColliderComponent&) = delete;

    Rect GetAABB() const;
    void Render() const override;

private:
    float m_Width;
    float m_Height;
    float m_OffsetX;
    float m_OffsetY;
};

