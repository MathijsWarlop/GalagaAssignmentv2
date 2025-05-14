#pragma once
#include <vector>
#include "BezierCurve.h"

class BezierPath
{
public:
    void AddCurve(const BezierCurve& curve)
    {
        m_Curves.push_back(curve);
    }

    glm::vec2 GetPoint(float t) const
    {
        if (m_Curves.empty()) return {};

        float scaledT = t * m_Curves.size();
        int curveIndex = static_cast<int>(scaledT);
        float localT = scaledT - curveIndex;

        if (curveIndex >= static_cast<int>(m_Curves.size()))
        {
            curveIndex = static_cast<int>(m_Curves.size()) - 1;
            localT = 1.0f;
        }

        return m_Curves[curveIndex].GetPoint(localT);
    }

private:
    std::vector<BezierCurve> m_Curves;
};
