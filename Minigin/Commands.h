#pragma once
#include "GameObject.h"
#include <iostream>
#include "command.h"
#include "HealthComponent.h"
#include "ScoreComponent.h"
#include "SoundSystem.h"
#include "PlayerBeamAttackComponent.h"
#include "InitialsInputComponent.h"
#include "WaveManager.h"
#include "WaveManagerComponent.h"

class SkipWaveCommand : public Command
{
public:
    SkipWaveCommand(WaveManagerComponent* waveManager)
        : m_WaveManager(waveManager) {
    }

    void Execute() override
    {
        if (m_WaveManager)
        {
            m_WaveManager->SkipCurrentWave();
        }
    }
private:
    WaveManagerComponent* m_WaveManager;
};


//class JumpCommand : public Command
//{
//public:
//    void Execute() override
//    {
//        std::cout << "Player jumps!\n";
//    }
//};
class ShootCommand final : public Command {
public:
    // Take a raw pointer (non-owning)
    explicit ShootCommand(dae::GameObject* ship)
        : m_Ship(ship) {
    }

    void Execute() override;



    static void OnBulletDestroyed() {
        if (s_ActiveBullets > 0)
            --s_ActiveBullets;
    }

private:
    dae::GameObject* m_Ship;  // raw pointer, non-owning
    static inline int s_ActiveBullets = 0;
    static constexpr int MAX_BULLETS = 2;
};

class MoveCommand : public Command
{
public:
    MoveCommand(dae::GameObject* ship, glm::vec2 direction, float speed)
        : m_Ship(ship), m_Direction(direction), m_Speed(speed) {
    }

    void Execute() override
    {
        auto pos = m_Ship->GetPosition();
        m_Ship->SetPosition(pos.x + m_Direction.x * m_Speed, pos.y + m_Direction.y * m_Speed);
    }

private:
    dae::GameObject* m_Ship;  // raw pointer, non-owning
    glm::vec2 m_Direction;
    float m_Speed;
};

class TriggerBeamCommand : public Command
{
public:
    TriggerBeamCommand(dae::GameObject* shooter, dae::GameObject* target)
        : m_Shooter(shooter), m_Target(target) {
    }

    void Execute() override
    {
        if (!m_Shooter || !m_Target) return;

        auto* beamComp = m_Shooter->GetComponent<PlayerBeamAttackComponent>();
        if (!beamComp || beamComp->IsActive()) return; // return if its alr active

        glm::vec2 targetPos = m_Target->GetPosition();
        beamComp->StartBeamAttack(targetPos);
    }


private:
    dae::GameObject* m_Shooter;
    dae::GameObject* m_Target;
};
class ToggleMuteCommand final : public Command
{
public:
    void Execute() override
    {
        auto& soundSystem = service_locator::get_sound_system();
        static bool isMuted = false;

        isMuted = !isMuted;
        soundSystem.toggleMute();
    }
};






