#pragma once
#include <vector>
#include <memory>

class WaveController
{
public:
    WaveController(float speed, float leftBound, float rightBound)
        : m_Speed(speed), m_LeftBound(leftBound), m_RightBound(rightBound),
        m_Direction(1.0f), m_OffsetX(0.0f) {
    }

    void Update(float deltaTime)
    {
        m_OffsetX += m_Speed * m_Direction * deltaTime;

        if (m_OffsetX < m_LeftBound)
        {
            m_OffsetX = m_LeftBound;
            m_Direction = 1.0f;
        }
        else if (m_OffsetX > m_RightBound)
        {
            m_OffsetX = m_RightBound;
            m_Direction = -1.0f;
        }
    }

    float GetOffsetX() const { return m_OffsetX; }

private:
    float m_Speed;
    float m_LeftBound;
    float m_RightBound;
    float m_Direction;
    float m_OffsetX;
};

