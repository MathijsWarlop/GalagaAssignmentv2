#pragma once

class BulletStatsManager final
{
public:
    void BulletFired() { 
        //std::cout << "fired";
        ++m_TotalFired;
    }
    void BulletMissed() {
        //std::cout << "Missed";
        ++m_TotalMisses;
    }

    int GetTotalFired() const { return m_TotalFired; }
    int GetTotalHit() const { return m_TotalFired; }

    float GetAccuracy() const
    {

        if (m_TotalFired == 0)
            return 0.f;
        int hits = m_TotalFired - m_TotalMisses;

        //std::cout << "m_TotalFired: " << m_TotalFired << std::endl << "m_TotalMisses: " << m_TotalMisses << std::endl << "hits: " << hits << std::endl;

        return (100.f * hits) / m_TotalFired;
    }




    void Reset()
    {
        m_TotalMisses = 0;
        m_TotalFired = 0;
    }

private:
    int m_TotalMisses{ 0 };
    int m_TotalFired{ 0 };
};
