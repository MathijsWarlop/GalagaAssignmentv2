#pragma once
#include "BaseComponent.h"
#include "Observer.h"
#include "Event.h"
#include <vector>
#include <memory>
#include <algorithm>

namespace dae
{
    class ObserverComponent : public BaseComponent
    {
    public:
        ObserverComponent(GameObject* pOwner)
            : BaseComponent(pOwner)
        {
        }

        void RegisterObserver(Observer* observer)
        {
            if (observer && std::find(m_Observers.begin(), m_Observers.end(), observer) == m_Observers.end())
            {
                m_Observers.push_back(observer);
            }
        }

        void UnregisterObserver(Observer* observer)
        {
            m_Observers.erase(
                std::remove(m_Observers.begin(), m_Observers.end(), observer),
                m_Observers.end()
            );
        }

        void NotifyObservers(const Event& event)
        {
            for (const auto& observer : m_Observers)
            {
                if (observer)
                    observer->Notify(event, GetOwner());
            }
        }

    private:
        std::vector<Observer*> m_Observers;
    };
}
