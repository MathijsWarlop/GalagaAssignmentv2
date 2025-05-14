#include "Scene.h"
#include "GameObject.h"

#include <algorithm>

using namespace dae;

unsigned int Scene::m_idCounter = 0;

Scene::Scene(const std::string& name) : m_name(name) {}

Scene::~Scene() = default;

void Scene::Add(std::shared_ptr<GameObject> object)
{
	m_objects.emplace_back(std::move(object));
}

void Scene::Remove(std::shared_ptr<GameObject> object)
{
	m_objects.erase(std::remove(m_objects.begin(), m_objects.end(), object), m_objects.end());
}

void Scene::RemoveAll()
{
	m_objects.clear();
}

void Scene::Update(float deltaTime)
{
	for(auto& object : m_objects)
	{
		object->Update(deltaTime);
	}

	// Remove all GameObjects that are marked for deletion
	m_objects.erase(std::remove_if(m_objects.begin(), m_objects.end(),
		[](const std::shared_ptr<GameObject>& obj) {
			return obj->IsMarkedForDeletion();
		}), m_objects.end());

}
void Scene::FixedUpdate(const float& fixedTimeStep)
{
	for (auto& object : m_objects)
	{
		object->FixedUpdate(fixedTimeStep);
	}
}
void Scene::LateUpdate()
{
	for (auto& object : m_objects)
	{
		object->LateUpdate();
	}
}

void Scene::Render() const
{
	for (const auto& object : m_objects)
	{
		object->Render();
	}
}

// Scene.cpp
void dae::Scene::Cleanup()
{
	for (const auto& gameObject : m_objects)
	{
		gameObject->RemoveMarkedComponents();
	}

	// Remove GameObjects marked for deletion
	m_objects.erase(
		std::remove_if(m_objects.begin(), m_objects.end(),
			[](const std::shared_ptr<GameObject>& obj) {
				return obj->IsMarkedForDeletion();
			}),
		m_objects.end());
}




