#pragma once

class BezierCurve
{
public:
    BezierCurve(const glm::vec2& p0, const glm::vec2& p1, const glm::vec2& p2, const glm::vec2& p3)
        : m_P0(p0), m_P1(p1), m_P2(p2), m_P3(p3) {
    }

    glm::vec2 GetPoint(float t) const
    {
        float oneMinusT = 1.0f - t;
        return oneMinusT * oneMinusT * oneMinusT * m_P0 +
            3.0f * oneMinusT * oneMinusT * t * m_P1 +
            3.0f * oneMinusT * t * t * m_P2 +
            t * t * t * m_P3;
    }

private:
    glm::vec2 m_P0, m_P1, m_P2, m_P3;
};
