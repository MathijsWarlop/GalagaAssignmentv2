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

        void RegisterObserver(std::unique_ptr<Observer> observer)
        {
            if (observer)
            {
                m_Observers.push_back(std::move(observer));
            }
        }

        void UnregisterObserver(Observer* observer)
        {
            m_Observers.erase(
                std::remove_if(m_Observers.begin(), m_Observers.end(),
                    [observer](const std::unique_ptr<Observer>& owned) { return owned.get() == observer; }),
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
        std::vector<std::unique_ptr<Observer>> m_Observers;
    };
}
