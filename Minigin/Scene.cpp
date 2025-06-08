#include "GameObject.h"
#include "Scene.h"


#include <algorithm>

using namespace dae;

unsigned int Scene::m_idCounter = 0;

Scene::Scene(const std::string& name) : m_name(name) {}

Scene::~Scene() = default;

void Scene::Add(std::unique_ptr<GameObject> object)
{
	//std::cout << "Added to Scene: " << object.get() << "\n";
	m_objects.emplace_back(std::move(object));
}

void Scene::AddToQueue(std::unique_ptr<GameObject> object)
{
	m_queuedAddObjects.emplace_back(std::move(object));
}

void Scene::Remove(GameObject* object)
{
	m_objects.erase(std::remove_if(m_objects.begin(), m_objects.end(),
		[object](const std::unique_ptr<GameObject>& obj) {
			return obj.get() == object;
		}), m_objects.end());

	if (m_Player == object)
		m_Player = nullptr;
}

void Scene::RemoveAll()
{
	m_objects.clear();
	m_Player = nullptr;
}

void Scene::Update(float deltaTime)
{
	for (auto& object : m_objects)
	{
		object->Update(deltaTime);
	}
}
void Scene::FixedUpdate(const float& fixedTimeStep)
{
	for (auto& object : m_objects)
	{
		object->FixedUpdate(fixedTimeStep);
	}

}

void Scene::ProcessQueuedAdditions()
{
	for (auto& obj : m_queuedAddObjects)
	{
		m_objects.push_back(std::move(obj));
	}
	m_queuedAddObjects.clear();
}

void Scene::LateUpdate()
{
	for (auto& object : m_objects)
	{
		object->LateUpdate();
	};
	// Remove all GameObjects that are marked for deletion
	m_objects.erase(
		std::remove_if(m_objects.begin(), m_objects.end(),
			[](const std::unique_ptr<GameObject>& obj) {
				return obj->IsMarkedForDeletion();
			}),
		m_objects.end());

	ProcessQueuedAdditions();
}	

void Scene::Render() const
{
	for (const auto& object : m_objects)
	{
		object->Render();
	}
}


//void Scene::Cleanup()
//{
//	//for (const auto& gameObject : m_objects)
//	//{
//	//	gameObject->RemoveMarkedComponents();
//	//}
//
//	m_objects.erase(
//		std::remove_if(m_objects.begin(), m_objects.end(),
//			[](const std::unique_ptr<GameObject>& obj) {
//				return obj->IsMarkedForDeletion();
//			}),
//		m_objects.end());
//}