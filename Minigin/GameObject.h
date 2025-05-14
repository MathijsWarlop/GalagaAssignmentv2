#pragma once

#include <memory>
#include <vector>
#include <string>
#include <type_traits>
#include "Transform.h"
#include "BaseComponent.h"
#include "Texture2D.h"
#include "Observer.h" 
#include "Event.h"
#include <iostream>
#include "ObjectTag.h"

namespace dae
{


    class GameObject final
    {
    public:
        GameObject();
        virtual ~GameObject();

        GameObject(const GameObject& other) = delete;
        GameObject(GameObject&& other) = delete;
        GameObject& operator=(const GameObject& other) = delete;
        GameObject& operator=(GameObject&& other) = delete;

        virtual void Update(float deltaTime);
        virtual void FixedUpdate(float fixedTimeStep);
        void LateUpdate();
        virtual void Render() const;

        void SetTexture(const std::string& filename);
        void SetPosition(float x, float y);
        glm::vec3& GetPosition();

        void SetDirty(bool dirty = true);
        bool IsDirty() const;
        void UpdateWorldPosition();

        template <typename T, typename... Args>
        T* AddComponent(Args&&... args)
        {
            static_assert(std::is_base_of<BaseComponent, T>::value, "T must inherit from BaseComponent");

            auto component = std::make_unique<T>(this, std::forward<Args>(args)...);
            auto rawPtr = component.get();
            m_components.push_back(std::move(component));
            return rawPtr;
        }

        template <typename T>
        void RemoveComponent()
        {
            static_assert(std::is_base_of<BaseComponent, T>::value, "T must inherit from BaseComponent");

            auto it = std::remove_if(m_components.begin(), m_components.end(),
                [](const std::unique_ptr<BaseComponent>& component) {
                    return dynamic_cast<T*>(component.get()) != nullptr;
                });

            if (it != m_components.end())
            {
                m_components.erase(it, m_components.end());
            }
        }

        bool UnregisterComponent(BaseComponent* component)
        {
            auto it = std::remove_if(m_components.begin(), m_components.end(),
                [&](const std::unique_ptr<BaseComponent>& comp) {
                    return comp.get() == component;
                });

            if (it != m_components.end())
            {
                m_components.erase(it, m_components.end());
                return true;
            }
            return false;
        }

        template <typename T>
        T* GetComponent()
        {
            static_assert(std::is_base_of<BaseComponent, T>::value, "T must inherit from BaseComponent");

            for (auto& component : m_components)
            {
                if (component)  // Check for null pointer
                {
                    if (auto ptr = dynamic_cast<T*>(component.get()))
                    {
                        return ptr;
                    }
                }
                else
                {
                    // Log if component is null
                    std::cout << "Component is null\n";
                }
            }
            return nullptr;
        }

        template <typename T>
        bool HasComponent() const
        {
            static_assert(std::is_base_of<BaseComponent, T>::value, "T must inherit from BaseComponent");

            for (const auto& component : m_components)
            {
                if (dynamic_cast<T*>(component.get()))
                {
                    return true;
                }
            }
            return false;
        }

        void MarkForDeletion() { m_MarkedForDeletion = true; }
        bool IsMarkedForDeletion() const { return m_MarkedForDeletion; }
        void RemoveMarkedComponents();

        bool IsChild(GameObject* potentialChild) const;
        const std::vector<GameObject*>& GetChildren() const;
        GameObject* GetParent() const;
        void SetParent(GameObject* parent);

        void SetTag(ObjectTag tag) { m_Tag = tag; }
        ObjectTag GetTag() const { return m_Tag; }

    private:
        std::vector<std::unique_ptr<BaseComponent>> m_components;
        Transform m_transform{};
        std::shared_ptr<Texture2D> m_texture;
        bool m_MarkedForDeletion{ false };

        GameObject* m_parent{ nullptr };
        std::vector<GameObject*> m_children;

        bool m_isDirty{ true };
        glm::vec3 m_worldPosition{ 0.0f };

        ObjectTag m_Tag = ObjectTag::None;
    };
}