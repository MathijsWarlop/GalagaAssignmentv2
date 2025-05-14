#pragma once
#include <vector>

class Formation
{
public:
    Formation(int columns, int rows, glm::vec2 startPos, float spacingX, float spacingY)
        : m_Columns(columns), m_Rows(rows), m_StartPos(startPos), m_SpacingX(spacingX), m_SpacingY(spacingY) {
    }

    glm::vec2 GetPosition(int index) const
    {
        int row = index / m_Columns;
        int col = index % m_Columns;
        return { m_StartPos.x + col * m_SpacingX, m_StartPos.y + row * m_SpacingY };
    }

    int GetCount() const { return m_Columns * m_Rows; }

private:
    int m_Columns;
    int m_Rows;
    glm::vec2 m_StartPos;
    float m_SpacingX;
    float m_SpacingY;
};
