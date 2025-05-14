#pragma once
#include "BaseComponent.h"
#include "Event.h"
#include "GameObject.h"
#include "ObserverComponent.h" 
#include "VisualEffectManager.h" 
#include "EnemyAIComponent.h"
namespace dae
{
    class HealthComponent : public BaseComponent {
    public:
        explicit HealthComponent(GameObject* owner, int maxHealth)
            : BaseComponent(owner), m_Health(maxHealth), m_MaxHealth(maxHealth) {
        }

        void TakeDamage(int damage) {
            if (m_Health <= 0) return; // Already dead, ignore further damage

            m_Health -= damage;

            //std::cout << "Health: " << m_Health << std::endl;

            // Notify observers of health change
            if (auto obsComp = GetOwner()->GetComponent<ObserverComponent>()) {
                Event healthEvent(make_sdbm_hash("HealthChanged"));
                healthEvent.AddArgument(m_Health);
                obsComp->NotifyObservers(healthEvent);
            }

            auto* owner = GetOwner();
            if (owner->GetTag() == ObjectTag::Enemy) {
                if (m_Health <= 10) {

                    if (auto ai = owner->GetComponent<EnemyAIComponent>()) {
                        if (ai->GetEnemyType() == EnemyType::Boss) {
                            if (auto sprite = owner->GetComponent<SpriteSheetComponent>()) {
                                sprite->ChangeSpriteSheet("Baddie1B-Idle.png", 16, 16, 2);
                            }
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

        void NotifyDeath() {
            auto* owner = GetOwner();
            switch (owner->GetTag()) {
            case ObjectTag::Enemy:
            {
                VisualEffectManager::Get().PlayEnemyDeath(owner);
                owner->MarkForDeletion(); // <--- Ensure it's marked for deletion
                break;
            }

            case ObjectTag::Player:
            {
                std::cout << "Player died!\n";
                if (auto obsComp = owner->GetComponent<ObserverComponent>()) {
                    Event e(make_sdbm_hash("PlayerDied"));
                    obsComp->NotifyObservers(e);
                }
                break;
            }
            default:
                owner->MarkForDeletion(); // Safe fallback
                break;
            }
        }

    };
}
