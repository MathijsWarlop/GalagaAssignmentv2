#include "GameObject.h"
#include "ResourceManager.h"
#include "Renderer.h"
#include <algorithm>
#include <iostream>
#include "Observer.h"

namespace dae
{
    GameObject::GameObject()
        : m_parent(nullptr), m_isDirty(true), m_worldPosition(0.0f, 0.0f, 0.0f), m_MarkedForDeletion(false)
    {
    }

    GameObject::~GameObject()
    {
        // Detach from parent if this object is a child
        if (m_parent)
        {
            SetParent(nullptr);
        }

         //Clear children (should already be deleted in LateUpdate)
        m_children.clear();

         //Clear components (should already be deleted in LateUpdate)
        m_components.clear();
    }

    void GameObject::Update(float deltaTime)
    {
        //assert(this && "GameObject::Update called on null pointer!");
        //std::cout << "Updating GameObject at " << static_cast<const void*>(this) << std::endl;

        if (IsMarkedForDeletion())
        {
            //std::cout << " -- marked for deletion, skipping update." << std::endl;
            return;
        }

       // std::cout << " -- running Update." << std::endl;

        int compIndex = 0;
        for (auto& component : m_components)
        {
            if (component->IsMarkedForDeletion())
                continue;

           // std::cout << "   Updating component #" << compIndex << std::endl;
            component->Update(deltaTime);
            ++compIndex;
        }

        int childIndex = 0;
        for (auto& child : m_children)
        {
            if (child->IsMarkedForDeletion())
                continue;

           // std::cout << "   Updating child #" << childIndex << std::endl;
            child->Update(deltaTime);
            ++childIndex;
        }
    }



    void GameObject::FixedUpdate(float fixedTimeStep)
    {
        if (IsMarkedForDeletion())
            return;

        for (auto& component : m_components)
        {
            component->FixedUpdate(fixedTimeStep);
        }

        for (auto& child : m_children)
        {
            child->FixedUpdate(fixedTimeStep);
        }
    }

    void GameObject::LateUpdate()
    {
        //if (IsMarkedForDeletion())
         //   return;

        // Erase components marked for deletion first
        m_components.erase(
            std::remove_if(m_components.begin(), m_components.end(),
                [](const std::unique_ptr<BaseComponent>& component) {
                    return component->IsMarkedForDeletion();
                }),
            m_components.end());

        // Erase children marked for deletion first
        m_children.erase(
            std::remove_if(m_children.begin(), m_children.end(),
                [](const std::unique_ptr<GameObject>& child) {
                    return child->IsMarkedForDeletion();
                }),
            m_children.end());

        // Call LateUpdate on all components
        for (auto& component : m_components)
        {
            component->LateUpdate();
        }

        // Call LateUpdate on all children
        for (auto& child : m_children)
        {
            child->LateUpdate();
        }
    }




    void GameObject::Render() const
    {
        if (IsMarkedForDeletion())
           return;

        if (m_texture)
        {
            const auto& pos = m_worldPosition;
            Renderer::GetInstance().RenderTexture(*m_texture, pos.x, pos.y);
        }

        for (const auto& component : m_components)
        {
            component->Render();
        }

        for (const auto& child : m_children)
        {
            child->Render();
        }
    }

    void GameObject::SetTexture(const std::string& filename)
    {
        m_texture = ResourceManager::GetInstance().LoadTexture(filename);
    }

    void GameObject::SetPosition(float x, float y)
    {
        m_transform.SetPosition(x, y, 0.0f);
        UpdateWorldPosition();
        SetDirty();
    }

    glm::vec3& GameObject::GetPosition()
    {
        return m_worldPosition;
    }

    void GameObject::SetDirty(bool dirty)
    {
        m_isDirty = dirty;
        if (dirty)
        {
            for (auto& child : m_children)
            {
                child->SetDirty();
            }
        }
    }

    bool GameObject::IsDirty() const
    {
        return m_isDirty;
    }

    void GameObject::UpdateWorldPosition()
    {
        if (m_parent)
        {
            if (m_parent->IsDirty())
            {
                m_parent->UpdateWorldPosition();
            }
            m_worldPosition = m_parent->m_worldPosition + m_transform.GetPosition();
        }
        else
        {
            m_worldPosition = m_transform.GetPosition();
        }
        m_isDirty = false;
    }
    void GameObject::SetParent(GameObject* parent)
    {
        if (parent == this || IsChild(parent))
            return;

        glm::vec3 oldWorldPosition = m_worldPosition;

        // Remove from old parent
        if (m_parent)
        {
            auto& siblings = m_parent->m_children;
            auto it = std::find_if(siblings.begin(), siblings.end(),
                [this](const std::unique_ptr<GameObject>& child)
                {
                    return child.get() == this;
                });

            if (it != siblings.end())
            {
                // Transfer ownership to temporary and erase
                std::unique_ptr<GameObject> self = std::move(*it);
                siblings.erase(it);

                m_parent = nullptr; // clear old parent before re-assigning
                // Attach to new parent, if exists
                if (parent)
                {
                    if (parent->IsDirty())
                        parent->UpdateWorldPosition();

                    glm::vec3 newLocalPosition = oldWorldPosition - parent->m_worldPosition;
                    m_transform.SetPosition(newLocalPosition.x, newLocalPosition.y, newLocalPosition.z);

                    parent->m_children.push_back(std::move(self));
                    self->m_parent = parent; // `self` is still `this`
                }
                else
                {
                    // Set position to old world pos
                    m_transform.SetPosition(oldWorldPosition.x, oldWorldPosition.y, oldWorldPosition.z);
                }

                SetDirty();
                return; // we're done
            }
        }

        // If we reach here, `this` had no parent
        m_parent = parent;

        if (m_parent)
        {
            // Since the object was never owned, log error or crash — we don't have a unique_ptr to move in
            assert(false && "SetParent called on unowned GameObject; you must manage ownership and pass unique_ptr.");
        }

        m_transform.SetPosition(oldWorldPosition.x, oldWorldPosition.y, oldWorldPosition.z);
        SetDirty();
    }


    bool GameObject::IsChild(GameObject* potentialChild) const
    {
        for (const auto& child : m_children)
        {
            if (child.get() == potentialChild || child->IsChild(potentialChild))
                return true;
        }
        return false;
    }


    const std::vector<std::unique_ptr<GameObject>>& GameObject::GetChildren() const
    {
        return m_children;
    }


    GameObject* GameObject::GetParent() const
    {
        return m_parent;
    }

    void GameObject::MarkForDeletion()
    {
        m_MarkedForDeletion = true;
        //Optionally mark all children for deletion too, if you want cascading deletes
        for (auto& child : m_children)
        {
            child->MarkForDeletion();
        }
        // Mark components too
        for (auto& component : m_components)
        {
            component->MarkForDeletion();
        }
    }

    bool GameObject::IsMarkedForDeletion() const
    {
            return m_MarkedForDeletion;
    }
    //void GameObject::RemoveMarkedComponents()
    //{
    //    // Remove marked components from this object
    //    m_components.erase(std::remove_if(m_components.begin(), m_components.end(),
    //        [](const std::unique_ptr<BaseComponent>& component) {
    //            return component->IsMarkedForDeletion(); // assuming you have this method
    //        }), m_components.end());
    //
    //    // Recursively remove children marked for deletion
    //    m_children.erase(std::remove_if(m_children.begin(), m_children.end(),
    //        [](const std::unique_ptr<GameObject>& child) {
    //            return child->IsMarkedForDeletion();
    //        }), m_children.end());
    //
    //    // Recursively call on remaining children
    //    for (auto& child : m_children)
    //    {
    //        child->RemoveMarkedComponents();
    //    }
    //} // self


}
