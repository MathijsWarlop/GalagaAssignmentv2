#pragma once
#include "BaseComponent.h"
#include "Event.h"
#include "GameObject.h"
#include "ObserverComponent.h" 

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

            // Notify observers of health change
            if (auto obsComp = GetOwner()->GetComponent<ObserverComponent>()) {
                Event healthEvent(make_sdbm_hash("HealthChanged"));
                healthEvent.AddArgument(m_Health);
                obsComp->NotifyObservers(healthEvent);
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
            if (auto obsComp = GetOwner()->GetComponent<ObserverComponent>()) {
                Event e(make_sdbm_hash("ShipDestroyed"));
                obsComp->NotifyObservers(e);
            }
        }
    };
}
