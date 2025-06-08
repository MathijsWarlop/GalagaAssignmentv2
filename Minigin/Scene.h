#pragma once
#include "GameObject.h"
#include "SceneManager.h"

namespace dae
{
	class GameObject;
	class Scene final
	{
		friend Scene& SceneManager::CreateScene(const std::string& name);
	public:
		void Add(std::unique_ptr<GameObject> object);
		void AddToQueue(std::unique_ptr<GameObject> object);
		void Remove(GameObject* object);
		void RemoveAll();

		void Update(float deltaTime);
		void FixedUpdate(const float& fixedTimeStep);
		void LateUpdate();
		void ProcessQueuedAdditions();
		void Render() const;
		//void Cleanup();

		void SetPlayer(GameObject* player)
		{
			m_Player = player;
		}

		GameObject* GetPlayer() const
		{
			return m_Player;
		}

		const std::string& GetName() const { return m_name; };

		~Scene();
		Scene(const Scene& other) = delete;
		Scene(Scene&& other) = delete;
		Scene& operator=(const Scene& other) = delete;
		Scene& operator=(Scene&& other) = delete;

		explicit Scene(const std::string& name);

	private:
		std::string m_name;
		GameObject* m_Player = nullptr; // non-owning raw pointer

		std::vector<std::unique_ptr<GameObject>> m_objects{};
		static unsigned int m_idCounter;
		std::vector<std::unique_ptr<GameObject>> m_queuedAddObjects;
	};
}
