//#include <SDL.h>

//#if _DEBUG
//// ReSharper disable once CppUnusedIncludeDirective
//#if __has_include(<vld.h>)
//#include <vld.h>
//#endif
//#endif
//
#include "Minigin.h"
#include "Sceneloaders.h"
//#include "SceneManager.h"
// 
//#include "ResourceManager.h"
//#include "TextObject.h"
//#include "Scene.h"
//#include "GameObject.h"
////gameObjects
//#include "FPSCounter.h"
////#include <steam_api.h>
//#include <SDL_gamecontroller.h>
//#include <SDL.h>
//#include "InputManager.h" 
//#include "GameObject.h"
//#include "FPSCounterComponent.h"
//#include "TextRendererComponent.h"
//#include "Commands.h"
//
//#include "ObserverComponent.h"
//#include "Healthobserver.h"
//#include "ScoreObserver.h"
//#include "HealthComponent.h"
//#include "ScoreComponent.h"
//#include "AchievementObserver.h"
//#include "SoundSystem.h"
//#include "SDLSoundSystem.h"
//#include "EnemyAIComponent.h"
//#include "ScrollingBackgroundComponent.h"
//#include "CollisionSystem.h"
//#include "ColliderComponent.h"
//#include "SpriteSheetComponent.h"
//#include "CollisionSystemUpdaterComponent.h"
//#include "WaveManager.h"
//#include "WaveManagerComponent.h"
//
//
//using namespace dae;
//
//void load()
//{
//	auto& scene = dae::SceneManager::GetInstance().CreateScene("Demo");
//
//	auto collisionUpdater = std::make_shared<dae::GameObject>();
//	collisionUpdater->AddComponent<CollisionSystemUpdaterComponent>();
//	scene.Add(collisionUpdater);
//
//	auto go = std::make_shared<dae::GameObject>();
//	go->SetPosition(0, -640);
//	go->SetTexture("space1.png");
//	go->AddComponent<ScrollingBackgroundComponent>(300.0f, 1280.0f); // scrolling speed and texture height
//	scene.Add(go);
//
//	// FPS COUNTER
//	auto fpsCounterObject = std::make_shared<GameObject>();
//	fpsCounterObject->AddComponent<FPSCounterComponent>();
//	fpsCounterObject->AddComponent<dae::TextRendererComponent>("FPS: 0", 2.f, 2.f);
//	scene.Add(fpsCounterObject);
//
//	auto UI = std::make_shared<GameObject>();
//	UI->AddComponent<dae::TextRendererComponent>("WASD to move", 2.f, 20.f);
//	UI->AddComponent<dae::TextRendererComponent>("J to shoot", 2.f, 40.f);
//	scene.Add(UI);
//
//	// UI ELEMENTS
//	auto ShipControllerUIHealth = std::make_shared<GameObject>();
//	ShipControllerUIHealth->AddComponent<TextRendererComponent>("100", 560.f, 60.f);
//	scene.Add(ShipControllerUIHealth);
//
//	auto ShipControllerScore = std::make_shared<GameObject>();
//	ShipControllerScore->AddComponent<TextRendererComponent>("0", 560.f, 80.f);
//	scene.Add(ShipControllerScore);
//
//	// SHIP 1
//	auto ship = std::make_shared<dae::GameObject>();
//	ship->SetTexture("ship.png");
//	ship->SetPosition(300, 400);
//	ship->AddComponent<dae::HealthComponent>(4);
//	ship->AddComponent<dae::ScoreComponent>();
//	ship->AddComponent<ColliderComponent>(32.f, 32.f);
//	ship->SetTag(ObjectTag::Player);
//
//	auto observerComp = ship->AddComponent<dae::ObserverComponent>();
//
//	auto icon1 = std::make_shared<dae::GameObject>();
//	auto icon2 = std::make_shared<dae::GameObject>();
//	auto icon3 = std::make_shared<dae::GameObject>();
//	icon1->SetTexture("ship.png");
//	icon1->SetPosition(20, 430);
//	icon2->SetTexture("ship.png");
//	icon2->SetPosition(50, 430);
//	icon3->SetTexture("ship.png");
//	icon3->SetPosition(80, 430);
//
//	std::vector<std::shared_ptr<GameObject>> lifeIcons = {
//	icon1, icon2, icon3
//	};
//	scene.Add(icon1);
//	scene.Add(icon2);
//	scene.Add(icon3);
//
//	observerComp->RegisterObserver(new HealthObserver(ShipControllerUIHealth, lifeIcons));
//
//	observerComp->RegisterObserver(new ScoreObserver(ShipControllerScore));
//
//	// Add ship to collision system directly using the singleton
//	CollisionSystem::GetInstance().AddGameObject(ship.get());
//
//	scene.Add(ship);
//
//	scene.SetPlayer(ship);
//
//
//	// ACHIEVEMENTS
//	auto achievementObserver = new AchievementObserver();
//	observerComp->RegisterObserver(achievementObserver);
//
//	// INPUT BINDINGS
//	auto& input = dae::InputManager::GetInstance();
//	constexpr float moveSpeed = 5.0f;
//
//	// Keyboard Input for Ship 
//	input.BindCommand(SDL_SCANCODE_W,
//		nullptr,
//		std::make_unique<MoveCommand>(ship, glm::vec2{ 0, -1 }, moveSpeed), nullptr, false);
//	input.BindCommand(SDL_SCANCODE_S,
//		nullptr,
//		std::make_unique<MoveCommand>(ship, glm::vec2{ 0, 1 }, moveSpeed), nullptr, false);
//	input.BindCommand(SDL_SCANCODE_A,
//		nullptr,
//		std::make_unique<MoveCommand>(ship, glm::vec2{ -1, 0 }, moveSpeed), nullptr, false);
//	input.BindCommand(SDL_SCANCODE_D,
//		nullptr,
//		std::make_unique<MoveCommand>(ship, glm::vec2{ 1, 0 }, moveSpeed), nullptr, false);
//
//	//shoot
//	input.BindCommand(SDL_SCANCODE_J,
//		std::make_unique<ShootCommand>(ship),
//		nullptr,
//		nullptr,
//		false);
//
//	// Debug Inputs (Damage & Score)
//	input.BindCommand(SDL_SCANCODE_K, std::make_unique<TakeDamageCommand>(ship, 10), nullptr, nullptr, false);
//	input.BindCommand(SDL_SCANCODE_L, std::make_unique<GainPointsCommand>(ship, 100), nullptr, nullptr, false);
//
//	// SOUNDS
//	service_locator::register_sound_system(std::make_unique<sdl_sound_system>());
//	auto& soundSystem = service_locator::get_sound_system();
//	soundSystem.addSound(1, "../Data/Sound/laser_default.wav");
//	soundSystem.addSound(2, "../Data/Sound/galaga_destroyed.wav");
//	soundSystem.addSound(3, "../Data/Sound/bossgalaga_destroyed.wav");
//
//	//ENEMIES
//	//WaveManager waveManager;
//	//waveManager.Initialize(scene);
//
//	auto waveManagerObject = std::make_shared<dae::GameObject>();
//	auto* waveManager = waveManagerObject->AddComponent<WaveManagerComponent>();
//	waveManager->Initialize(scene);
//	scene.Add(waveManagerObject);
//
//
//	//for (int i = 0; i < 8; ++i)
//	//{
//	//	auto enemy = CreateEnemy({ 100.f + i * 50.f, -50.f });
//	//	scene.Add(enemy);
//	//
//	//	// Add enemy to the collision system directly using the singleton
//	//	CollisionSystem::GetInstance().AddGameObject(enemy.get());
//	//}
//}
//
//void loadStartMenu()
//{
//	auto& scene = dae::SceneManager::GetInstance().CreateScene("StartMenu");
//
//	auto startText = std::make_shared<dae::GameObject>();
//	startText->AddComponent<dae::TextRendererComponent>("Press Enter to Start", 200.f, 300.f);
//	scene.Add(startText);
//
//	// Bind Enter key to switch scenes
//	auto& input = dae::InputManager::GetInstance();
//	input.BindCommand(SDL_SCANCODE_RETURN, std::make_unique<StartGameCommand>(), nullptr, nullptr, false);
//}

int main(int, char* []) {
	//if (!SteamAPI_Init())
	//{
	//	std::cerr << "Fatal Error - Steam must be running to play this game (SteamAPI_Init() failed)." << std::endl;
	//	return 1;
	//}
	//else
	//	std::cout << "Successfully initialized steam." << std::endl;

	dae::Minigin engine("../Data/");
	engine.Run(loadStartMenu);

	//SteamAPI_Shutdown();
	return 0;
}
