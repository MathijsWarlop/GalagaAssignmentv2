//#include <SDL.h>

#if _DEBUG
// ReSharper disable once CppUnusedIncludeDirective
#if __has_include(<vld.h>)
#include <vld.h>
#endif
#endif

#include "Minigin.h"
#include "SceneManager.h"
#include "ResourceManager.h"
#include "TextObject.h"
#include "Scene.h"
#include "GameObject.h"
//gameObjects
#include "FPSCounter.h"
//#include <steam_api.h>
#include <SDL_gamecontroller.h>
#include <SDL.h>
#include "InputManager.h" 
#include "GameObject.h"
#include "FPSCounterComponent.h"
#include "TextRendererComponent.h"
#include "Commands.h"
#include "ObserverComponent.h"
#include "Healthobserver.h"
#include "ScoreObserver.h"
#include "HealthComponent.h"
#include "ScoreComponent.h"
#include "AchievementObserver.h"
#include "SoundSystem.h"
#include "SDLSoundSystem.h"
#include "EnemyAIComponent.h"
#include "ScrollingBackgroundComponent.h"
#include "CollisionSystem.h"
#include "ColliderComponent.h"
#include "SpriteSheetComponent.h"
#include "CollisionSystemUpdaterComponent.h"
#include "WaveManager.h"


using namespace dae;

void load()
{
	auto& scene = dae::SceneManager::GetInstance().CreateScene("Demo");

	


	auto collisionUpdater = std::make_shared<dae::GameObject>();
	collisionUpdater->AddComponent<CollisionSystemUpdaterComponent>();
	scene.Add(collisionUpdater);

	auto go = std::make_shared<dae::GameObject>();
	go->SetPosition(0, -640);
	go->SetTexture("space1.png");
	go->AddComponent<ScrollingBackgroundComponent>(300.0f, 1280.0f); // scrolling speed and texture height
	scene.Add(go);

	// FPS COUNTER
	auto fpsCounterObject = std::make_shared<GameObject>();
	fpsCounterObject->AddComponent<FPSCounterComponent>();
	fpsCounterObject->AddComponent<dae::TextRendererComponent>("FPS: 0", 2.f, 2.f);
	scene.Add(fpsCounterObject);

	auto UI = std::make_shared<GameObject>();
	UI->AddComponent<dae::TextRendererComponent>("WASD to move", 2.f, 20.f);
	UI->AddComponent<dae::TextRendererComponent>("J to shoot", 2.f, 40.f);
	scene.Add(UI);

	// UI ELEMENTS
	auto ShipController2UIHealth = std::make_shared<GameObject>();
	ShipController2UIHealth->AddComponent<TextRendererComponent>("100", 560.f, 60.f);
	scene.Add(ShipController2UIHealth);

	auto ShipController2score = std::make_shared<GameObject>();
	ShipController2score->AddComponent<TextRendererComponent>("0", 560.f, 80.f);
	scene.Add(ShipController2score);

	// SHIP 2
	auto ship2 = std::make_shared<dae::GameObject>();
	ship2->SetTexture("ship.png");
	ship2->SetPosition(300, 400);
	ship2->AddComponent<dae::HealthComponent>(100);
	ship2->AddComponent<dae::ScoreComponent>();
	ship2->AddComponent<ColliderComponent>(32.f, 32.f);
	ship2->SetTag(ObjectTag::Player);

	auto observerComp2 = ship2->AddComponent<dae::ObserverComponent>();
	observerComp2->RegisterObserver(new HealthObserver(ShipController2UIHealth));
	observerComp2->RegisterObserver(new ScoreObserver(ShipController2score));

	// Add ship to collision system directly using the singleton
	CollisionSystem::GetInstance().AddGameObject(ship2.get());

	scene.Add(ship2);

	scene.SetPlayer(ship2);


	// ACHIEVEMENTS
	auto achievementObserver = new AchievementObserver();
	observerComp2->RegisterObserver(achievementObserver);

	// INPUT BINDINGS
	auto& input = dae::InputManager::GetInstance();
	constexpr float moveSpeed = 5.0f;

	// Keyboard Input for Ship 2
	input.BindCommand(SDL_SCANCODE_W,
		nullptr,
		std::make_unique<MoveCommand>(ship2, glm::vec2{ 0, -1 }, moveSpeed), nullptr, false);
	input.BindCommand(SDL_SCANCODE_S,
		nullptr,
		std::make_unique<MoveCommand>(ship2, glm::vec2{ 0, 1 }, moveSpeed), nullptr, false);
	input.BindCommand(SDL_SCANCODE_A,
		nullptr,
		std::make_unique<MoveCommand>(ship2, glm::vec2{ -1, 0 }, moveSpeed), nullptr, false);
	input.BindCommand(SDL_SCANCODE_D,
		nullptr,
		std::make_unique<MoveCommand>(ship2, glm::vec2{ 1, 0 }, moveSpeed), nullptr, false);

	//shoot
	input.BindCommand(SDL_SCANCODE_J,
		std::make_unique<ShootCommand>(ship2),
		nullptr,
		nullptr,
		false);

	// Debug Inputs (Damage & Score)
	input.BindCommand(SDL_SCANCODE_K, std::make_unique<TakeDamageCommand>(ship2, 10), nullptr, nullptr, false);
	input.BindCommand(SDL_SCANCODE_L, std::make_unique<GainPointsCommand>(ship2, 100), nullptr, nullptr, false);

	// SOUNDS
	service_locator::register_sound_system(std::make_unique<sdl_sound_system>());
	auto& soundSystem = service_locator::get_sound_system();
	soundSystem.addSound(1, "../Data/Sound/laser_default.wav");

	//ENEMIES
	WaveManager waveManager;
	waveManager.Initialize(scene);
	 
	
	//for (int i = 0; i < 8; ++i)
	//{
	//	auto enemy = CreateEnemy({ 100.f + i * 50.f, -50.f });
	//	scene.Add(enemy);
	//
	//	// Add enemy to the collision system directly using the singleton
	//	CollisionSystem::GetInstance().AddGameObject(enemy.get());
	//}
}



int main(int, char* []) {
	//if (!SteamAPI_Init())
	//{
	//	std::cerr << "Fatal Error - Steam must be running to play this game (SteamAPI_Init() failed)." << std::endl;
	//	return 1;
	//}
	//else
	//	std::cout << "Successfully initialized steam." << std::endl;
	dae::Minigin engine("../Data/");
	engine.Run(load);

	//SteamAPI_Shutdown();
	return 0;
}

//std::shared_ptr<dae::GameObject> CreateEnemy(glm::vec2 position)
//{
//	auto enemy = std::make_shared<dae::GameObject>();  // Create a new game object
//	enemy->SetPosition(position.x, position.y);  // Set the initial position of the enemy
//
//	// Add the sprite sheet component for enemy animation
//	enemy->AddComponent<SpriteSheetComponent>(
//		"Baddie1-Idle.png",   // Path to the sprite sheet texture
//		32, 32,               // Frame width and height
//		2,                    // Number of rows and columns
//		0.9f                  // Frame time in seconds
//	);
//
//	// Add health component with initial health of 10
//	enemy->AddComponent<dae::HealthComponent>(20);
//
//	// Add the AI component that controls the enemy's behavior using the finite state machine
//	enemy->AddComponent<EnemyAIComponent>();
//
//	// Add collider component for the enemy
//	enemy->AddComponent<ColliderComponent>(32.f, 32.f);  // Assuming 32x32 for the collider size
//
//	// Set the tag for the enemy object
//	enemy->SetTag(ObjectTag::Enemy);
//
//	return enemy;  // Return the enemy object
//}





