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
		void FixedUpdate(const float& fixedTimeStep); //mainly for physics
		void LateUpdate(); //for deletion
		void Render();
		dae::Scene* GetActiveScene();

		void ClearScenes()
		{
			m_pActiveScene = nullptr; // First unset active scene
			//for (auto& scene : m_scenes)
			//{
			//	scene->Cleanup(); // Only if implemented
			//}
			m_scenes.clear(); // Then clear scenes
		}




		//void Cleanup();


	private:
		friend class Singleton<SceneManager>;
		SceneManager() = default;
		std::vector<std::shared_ptr<Scene>> m_scenes;
		Scene* m_pActiveScene{ nullptr };
	};
}
