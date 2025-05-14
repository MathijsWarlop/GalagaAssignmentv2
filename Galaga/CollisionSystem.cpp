#include "CollisionSystem.h"
#include "GameObject.h"
#include "HealthComponent.h"
#include "ScoreComponent.h"
#include <iostream>

bool CollisionSystem::CheckCollision(const Rect& a, const Rect& b)
{
    return a.x < b.x + b.width &&
        a.x + a.width > b.x &&
        a.y < b.y + b.height &&
        a.y + a.height > b.y;
}

void CollisionSystem::RemoveCollider(ColliderComponent* collider)
{
    // Search for the game object that contains the collider and remove it from the m_GameObjects list
    m_GameObjects.erase(std::remove_if(m_GameObjects.begin(), m_GameObjects.end(),
        [collider](dae::GameObject* obj) {
            return obj->GetComponent<ColliderComponent>() == collider;
        }),
        m_GameObjects.end());
}



void CollisionSystem::Update(float deltaTime)
{
    deltaTime; // Unused

    // First, handle the removal of objects marked for deletion
    m_GameObjects.erase(std::remove_if(m_GameObjects.begin(), m_GameObjects.end(),
        [](dae::GameObject* obj) {
            return obj->IsMarkedForDeletion(); // Assuming you have this function
        }),
        m_GameObjects.end());

    for (size_t i = 0; i < m_GameObjects.size(); ++i)
    {
        for (size_t j = i + 1; j < m_GameObjects.size(); ++j)
        {
            auto* objA = m_GameObjects[i];
            auto* objB = m_GameObjects[j];

            auto* colliderA = objA->GetComponent<ColliderComponent>();
            auto* colliderB = objB->GetComponent<ColliderComponent>();

            if (colliderA && colliderB)
            {
                if (CheckCollision(colliderA->GetAABB(), colliderB->GetAABB()))
                {
                    auto tagA = objA->GetTag();
                    auto tagB = objB->GetTag();

                    // Player hits Enemy
                    if ((tagA == ObjectTag::Player && tagB == ObjectTag::Enemy) ||
                        (tagA == ObjectTag::Enemy && tagB == ObjectTag::Player))
                    {
                        std::cout << "Player hit enemy!" << std::endl;
						// damage player
                    }

                    if ((tagA == ObjectTag::Bullet && tagB == ObjectTag::Enemy) ||
                        (tagA == ObjectTag::Enemy && tagB == ObjectTag::Bullet))
                    {
                        //std::cout << "Bullet hit enemy!" << std::endl;

                        dae::GameObject* bullet = (tagA == ObjectTag::Bullet) ? objA : objB;
                        dae::GameObject* enemy = (tagA == ObjectTag::Enemy) ? objA : objB;

                        bullet->MarkForDeletion();

                        // Damage enemy
                        if (auto health = enemy->GetComponent<dae::HealthComponent>())
                        {
                            health->TakeDamage(10); 
                        }
                    }
                }
            }
        }
    }
}


