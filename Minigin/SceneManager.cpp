#include "SceneManager.h"
#include "Scene.h"

void dae::SceneManager::Update(float deltaTime)
{
	if (m_pActiveScene)
		m_pActiveScene->Update(deltaTime);
}
void dae::SceneManager::FixedUpdate(const float& fixedTimeStep)
{
	if (m_pActiveScene)
		m_pActiveScene->FixedUpdate(fixedTimeStep);
	
}
void dae::SceneManager::LateUpdate()
{
	if (m_pActiveScene)
		m_pActiveScene->LateUpdate();
	
}

void dae::SceneManager::Render()
{
	if (m_pActiveScene)
		m_pActiveScene->Render();
}

dae::Scene& dae::SceneManager::CreateScene(const std::string& name)
{
	const auto& scene = std::shared_ptr<Scene>(new Scene(name));
	m_scenes.push_back(scene);
	return *scene;
}

bool dae::SceneManager::HasScene(const std::string& name)
{
	for (const auto& scene : m_scenes)
	{
		if (scene->GetName() == name)
			return true;
	}
	return false;
}

bool dae::SceneManager::RemoveScene(const std::string& name)
{
	auto it = std::find_if(m_scenes.begin(), m_scenes.end(),
		[&name](const std::shared_ptr<Scene>& scene)
		{
			return scene->GetName() == name;
		});

	if (it != m_scenes.end())
	{
		if (m_pActiveScene == it->get())
		{
			// Try to set active to another scene if any
			m_pActiveScene = nullptr; // temporarily null
			m_scenes.erase(it);

			if (!m_scenes.empty())
			{
				m_pActiveScene = m_scenes.back().get(); // or choose which scene to activate
			}
			return true;
		}
		else
		{
			m_scenes.erase(it);
			return true;
		}
	}
	return false;
}




void dae::SceneManager::SetActiveScene(Scene* scene)
{
	m_pActiveScene = scene;
}

void dae::SceneManager::SetActiveSceneByName(const std::string& name)
{
	for (const auto& scene : m_scenes)
	{
		if (scene->GetName() == name)
		{
			m_pActiveScene = scene.get();
			printf("[SceneManager] Active scene set to: %s (ptr: %p)\n", name.c_str(), m_pActiveScene);
			return;
		}
	}
	printf("[SceneManager] Scene not found: %s\n", name.c_str());
}


dae::Scene* dae::SceneManager::GetActiveScene()
{
	if (!m_scenes.empty())
	{
		return m_scenes.back().get(); // Returns the last added scene
	}
	return nullptr;
}


//void dae::SceneManager::Cleanup()
//{
//	for (auto& scene : m_scenes)
//	{
//		scene->Cleanup(); // Implement this in Scene
//	}
//}
//
