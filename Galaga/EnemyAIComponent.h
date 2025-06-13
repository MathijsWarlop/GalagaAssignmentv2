#pragma once
#include "BaseComponent.h"
#include "GameObject.h"
#include <memory>
#include <functional>
#include "EnemyState.h"  

enum class EnemyType
{
    Bee,
	Butterfly,
    Boss,
};

class BezierPath;
class EnemyState;

class EnemyAIComponent : public dae::BaseComponent
{
public:
    EnemyAIComponent(dae::GameObject* pOwner, EnemyType type = EnemyType::Boss);



    void Update(float deltaTime) override;

    void ChangeState(std::unique_ptr<EnemyState> newState);

    dae::GameObject* GetGameObject() const { return GetOwner(); }

    EnemyType GetEnemyType() const { return m_Type; }
    void SetEnemyType(EnemyType type) { m_Type = type; }

    void StartBezierEntry(std::shared_ptr<BezierPath> path, float duration, float offset, glm::vec2 target);
    float m_HoverY{};

    int GetFormationIndex() const { return m_FormationIndex; }
    glm::vec2 GetFormationTarget() const { return m_FormationTarget; }

    void SetFormationTarget(glm::vec2 pos, int index)
    {
        m_FormationTarget = pos;
        m_FormationIndex = index;
    }

    template<typename T>
    bool IsInState() const
    {
        return dynamic_cast<T*>(m_pCurrentState.get()) != nullptr;
    }



    EnemyState* GetCurrentState() const { return m_pCurrentState.get(); }

    using OnDestroyCallback = std::function<void(EnemyAIComponent*)>;

    void RegisterOnDestroyCallback(OnDestroyCallback callback)
    {
        m_OnDestroyCallbacks.push_back(std::move(callback));
    }

    ~EnemyAIComponent()
    {
        std::cout << "deleted";

        // Optionally, set a flag that disables callback invocation if needed
        // or check validity in the callback itself

        for (auto& cb : m_OnDestroyCallbacks)
        {
            if (cb)
            {
                try
                {
                    cb(this);
                }
                catch (...)
                {
                    // Handle exceptions or ignore them to avoid crash on shutdown
                }
            }
        }
    }



private:
    std::unique_ptr<EnemyState> m_pCurrentState;
    float m_Accumulator = 0.0f;
    std::vector<OnDestroyCallback> m_OnDestroyCallbacks;
    friend class EnteringState;
    friend class HoveringState;

    float m_StartY{};
    

    EnemyType m_Type{};

    glm::vec2 m_FormationTarget{};
    int m_FormationIndex{ 0 };

    std::unique_ptr<EnemyState> m_pNextState;

};
