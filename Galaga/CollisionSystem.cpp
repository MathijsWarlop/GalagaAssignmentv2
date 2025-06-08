#include "CollisionSystem.h"
#include "GameObject.h"
#include "HealthComponent.h"
#include "ScoreComponent.h"
#include <iostream>
#include "HoveringState.h"
#include "BulletComponent.h"


bool CollisionSystem::CheckCollision(const Rect& a, const Rect& b)
{
    return a.x < b.x + b.width &&
        a.x + a.width > b.x &&
        a.y < b.y + b.height &&
        a.y + a.height > b.y;
}

void CollisionSystem::LateUpdate()
{
    //std::cout << "called";
    // Remove pointers to objects marked for deletion
    m_GameObjects.erase(std::remove_if(m_GameObjects.begin(), m_GameObjects.end(),
        [](dae::GameObject* obj) {
            return obj->IsMarkedForDeletion();
        }),
        m_GameObjects.end());
}


void CollisionSystem::Update(float)
{
    //std::cout << "collision Update";
 
   // m_GameObjects.erase(std::remove_if(m_GameObjects.begin(), m_GameObjects.end(),
   //     [](dae::GameObject* obj) {
   //         return obj->IsMarkedForDeletion();
   //     }),
   //     m_GameObjects.end());

    for (size_t i = 0; i < m_GameObjects.size(); ++i)
    {
        auto* objA = m_GameObjects[i];
        if (objA->IsMarkedForDeletion()) continue;

        for (size_t j = i + 1; j < m_GameObjects.size(); ++j)
        {
            auto* objB = m_GameObjects[j];
            if (objB->IsMarkedForDeletion()) continue;

            auto* colliderA = objA->GetComponent<ColliderComponent>();
            auto* colliderB = objB->GetComponent<ColliderComponent>();

            if (colliderA && colliderB && CheckCollision(colliderA->GetAABB(), colliderB->GetAABB()))
            {
                auto tagA = objA->GetTag();
                auto tagB = objB->GetTag();

                // === Player hits Enemy ===
                if ((tagA == ObjectTag::Player && tagB == ObjectTag::Enemy) ||
                    (tagA == ObjectTag::Enemy && tagB == ObjectTag::Player))
                {
                    std::cout << "Player hit enemy!" << std::endl;
                    dae::GameObject* player = (tagA == ObjectTag::Player) ? objA : objB;
                    if (!player->IsMarkedForDeletion())
                    {
                        if (auto health = player->GetComponent<dae::HealthComponent>())
                        {
                            health->TakeDamage(1);
                            player->SetPosition(300, 400);
                        }
                    }
                }

                // === Bullet hits Enemy ===
                if ((tagA == ObjectTag::Bullet && tagB == ObjectTag::Enemy) ||
                    (tagA == ObjectTag::Enemy && tagB == ObjectTag::Bullet))
                {

                    //std::cout << "BulletHit"; score
                    dae::GameObject* bullet = (tagA == ObjectTag::Bullet) ? objA : objB;
                    dae::GameObject* enemy = (tagA == ObjectTag::Enemy) ? objA : objB;

                    if (auto bulletComponent = bullet->GetComponent<dae::BulletComponent>())
                    {
                        if (const auto& callback = bulletComponent->GetDestroyCallback())
                            callback();
                    }

                    
                    bullet->MarkForDeletion();

                    if (!enemy->IsMarkedForDeletion())
                    {
                        if (auto health = enemy->GetComponent<dae::HealthComponent>())
                        {
                            health->TakeDamage(10);

                            if (health->GetHealth() <= 0)
                            {
                                //enemy->MarkForDeletion();

                                int scoreToAdd = 0;
                                if (auto enemyAI = enemy->GetComponent<EnemyAIComponent>())
                                {
                                    auto* state = enemyAI->GetCurrentState();
                                    bool isHovering = dynamic_cast<HoveringState*>(state) != nullptr;

                                    switch (enemyAI->GetEnemyType())
                                    {
                                    case EnemyType::Bee: scoreToAdd = isHovering ? 50 : 100; break;
                                    case EnemyType::Butterfly: scoreToAdd = isHovering ? 80 : 160; break;
                                    case EnemyType::Boss: scoreToAdd = isHovering ? 150 : 400; break;
                                    default: break;
                                    }
                                }

                                // Award score to all players
                                for (auto* obj : m_GameObjects)
                                {
                                    if (!obj->IsMarkedForDeletion() && obj->GetTag() == ObjectTag::Player)
                                    {
                                        if (auto score = obj->GetComponent<dae::ScoreComponent>())
                                            score->AddPoints(scoreToAdd);
                                    }
                                }
                            }
                        }
                    }
                }

                // === Enemy bullet hits Player ===
                if ((tagA == ObjectTag::EnemyBullet && tagB == ObjectTag::Player) ||
                    (tagA == ObjectTag::Player && tagB == ObjectTag::EnemyBullet))
                {
                    dae::GameObject* bullet = (tagA == ObjectTag::EnemyBullet) ? objA : objB;
                    dae::GameObject* player = (tagA == ObjectTag::Player) ? objA : objB;
                    ;
                    bullet->MarkForDeletion();

                    if (!player->IsMarkedForDeletion())
                    {
                        if (auto health = player->GetComponent<dae::HealthComponent>())
                        {
                            health->TakeDamage(1);
                            player->SetPosition(300, 400);
                        }
                    }
                }

                // === Beam hits Player ===
                if ((tagA == ObjectTag::Beam && tagB == ObjectTag::Player) ||
                    (tagA == ObjectTag::Player && tagB == ObjectTag::Beam))
                {
                    dae::GameObject* player = (tagA == ObjectTag::Player) ? objA : objB;

                    if (!player->IsMarkedForDeletion())
                    {
                        player->SetPosition(300, 400);
                        if (auto health = player->GetComponent<dae::HealthComponent>())
                        {
                            health->TakeDamage(1);
                            std::cout << "Beam hit player!" << std::endl;
                        }
                    }
                }
            }
        }
    }

}



