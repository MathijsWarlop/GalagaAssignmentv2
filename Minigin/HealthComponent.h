#pragma once
#include "BaseComponent.h"
#include "Event.h"
#include "GameObject.h"
#include "ObserverComponent.h"
#include "VisualEffectManager.h"
#include "EnemyAIComponent.h"
#include "SoundSystem.h"

namespace dae
{
    class HealthComponent : public BaseComponent {
    public:
        explicit HealthComponent(GameObject* owner, int maxHealth)
            : BaseComponent(owner)
            , m_Health(maxHealth)
            , m_MaxHealth(maxHealth)
            , m_CurrentCooldown(0.0f)
        {
        }

        void Update(float deltaTime) override {
            if (m_CurrentCooldown > 0.0f)
                m_CurrentCooldown -= deltaTime;
        }

        void TakeDamage(int damage) {
            auto* owner = GetOwner();
            if (m_Health <= 0 || m_CurrentCooldown > 0.0f && owner->GetTag() == ObjectTag::Player)
                return; // Already dead or still in cooldown

            m_Health -= damage;
            m_CurrentCooldown = m_DamageCooldown;

            // Notify observers of health change
            if (auto obsComp = GetOwner()->GetComponent<ObserverComponent>()) {
                Event healthEvent(make_sdbm_hash("HealthChanged"));
                healthEvent.AddArgument(m_Health);
                obsComp->NotifyObservers(healthEvent);
            }

            
            if (owner->GetTag() == ObjectTag::Enemy && m_Health <= 10) {
                if (auto ai = owner->GetComponent<EnemyAIComponent>()) {
                    if (ai->GetEnemyType() == EnemyType::Boss) {
                        if (auto sprite = owner->GetComponent<SpriteSheetComponent>()) {
                            sprite->ChangeSpriteSheet("Baddie1B-Idle.png", 16, 16, 2);
                        }
                    }
                }
            }

            if (m_Health <= 0) {
                m_Health = 0;
                NotifyDeath();
            }
        }

        int GetHealth() const { return m_Health; }

    private:
        int m_Health;
        int m_MaxHealth;

        float m_DamageCooldown{ 1.0f };     // Duration in seconds
        float m_CurrentCooldown{ 0.0f };    // Time left before next damage allowed

        void NotifyDeath() {
            auto& soundSystem = service_locator::get_sound_system();
            auto* owner = GetOwner();
            switch (owner->GetTag()) {
            case ObjectTag::Enemy:
                // Check if boss to play different sound
                if (auto ai = owner->GetComponent<EnemyAIComponent>()) {
                    if (ai->GetEnemyType() == EnemyType::Boss) {
                        // Play boss death sound
                        
                        soundSystem.play(3, 0.3f);
                    }
                    else {
                        // Play regular enemy death sound
                        soundSystem.play(2, 0.3f);
                    }
                }
                VisualEffectManager::Get().PlayEnemyDeath(owner);
                owner->MarkForDeletion();
                break;

            case ObjectTag::Player:
                std::cout << "Player died!\n";
                if (auto obsComp = owner->GetComponent<ObserverComponent>()) {
                    Event e(make_sdbm_hash("PlayerDied"));
                    obsComp->NotifyObservers(e);
                }
                break;

            default:
                owner->MarkForDeletion();
                break;
            }
        }

    };
}
