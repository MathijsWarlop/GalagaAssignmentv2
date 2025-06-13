#pragma once
#include <vector>
#include <string>
#include <memory>
#include "Singleton.h"

namespace dae
{
	class Scene;
	class SceneManager final : public Singleton<SceneManager>
	{
	public:
		Scene& CreateScene(const std::string& name);
		void SetActiveScene(Scene* scene);
		void SetActiveSceneByName(const std::string& name);
		bool HasScene(const std::string& name);
		bool RemoveScene(const std::string& name);
		void Update(float deltaTime);
		void FixedUpdate(const float& fixedTimeStep); 
		void LateUpdate(); 
		void Render();
		dae::Scene* GetActiveScene();

		void ClearScenes()
		{
			m_pActiveScene = nullptr; 
	
			m_scenes.clear(); 
		}

	private:
		friend class Singleton<SceneManager>;
		SceneManager() = default;
		std::vector<std::shared_ptr<Scene>> m_scenes;
		Scene* m_pActiveScene{ nullptr };
	};
}
