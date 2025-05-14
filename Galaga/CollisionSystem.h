#pragma once
#include <vector>
#include "ColliderComponent.h"
#include "GameObject.h"
#include "Singleton.h"

class CollisionSystem final : public dae::Singleton<CollisionSystem>
{
public:
    void Update(float deltaTime);
    void AddGameObject(dae::GameObject* obj) { m_GameObjects.push_back(obj); }
    void RemoveCollider(ColliderComponent* collider);
    static bool CheckCollision(const Rect& a, const Rect& b);

private:
    friend class dae::Singleton<CollisionSystem>;
    CollisionSystem() = default;
    std::vector<dae::GameObject*> m_GameObjects;
};
