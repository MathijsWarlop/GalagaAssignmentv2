//#include <SDL.h>
#pragma once

#if _DEBUG
// ReSharper disable once CppUnusedIncludeDirective
#if __has_include(<vld.h>)
#include <vld.h>
#endif
#endif
#include "GameObject.h"
#include "Minigin.h"
#include "SceneManager.h"
#include "ResourceManager.h"
#include "TextObject.h"
#include "Scene.h"

//gameObjects
#include "FPSCounter.h"
//#include <steam_api.h>
#include <SDL_gamecontroller.h>
#include <SDL.h>
#include "InputManager.h" 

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
#include "WaveManagerComponent.h"
#include "MenuSelectionComponent.h"
#include "VisualEffectFlushComponent.h"
#include "BulletStatsManager.h"
#include "BulletStatsHolderComponent.h"
#include "HighscoreManager.h"

#include "ServiceLocator.h"



std::shared_ptr<HighscoreManager> ServiceLocator::m_HighscoreManager = nullptr;

using namespace dae;

void InitGame(Scene& scene)
{
	auto highscoreManager = std::make_shared<HighscoreManager>();
	highscoreManager->Load(); // Load highscores on startup
	ServiceLocator::ProvideHighscoreManager(highscoreManager);

	auto obj = std::make_unique<dae::GameObject>();

	// update collision
	obj->AddComponent<CollisionSystemUpdaterComponent>();

	// update visual effects
	obj->AddComponent<VisualEffectUpdateComponent>();

	scene.Add(std::move(obj));
}
//the default 1 player using keyboard scene
void loadSinglePlayer()
{
	auto& sceneManager = dae::SceneManager::GetInstance();

	// Remove old scene if exists
	if (sceneManager.HasScene("SinglePlayer"))
		sceneManager.RemoveScene("SinglePlayer");

	// Create new scene
	auto& scene = sceneManager.CreateScene("SinglePlayer");

	// === Core Systems ===
	{
		InitGame(scene);
		
	

		

	}

	// === BulletStatsManager ===
	//auto bulletStats = std::make_unique<BulletStatsManager>();
	//
	//auto statsObj = std::make_unique<dae::GameObject>();
	//
	//// Add the manager as a member to the GameObject (like as a component or member)
	//statsObj->AddComponent<BulletStatsHolderComponent>(*bulletStats); // pass by reference
	//
	//// Store the manager inside the GameObject (optional, if you want)
	//// or just keep it local here if the lifetime is managed externally
	//
	//scene.Add(std::move(statsObj));



	//auto flushObj = std::make_unique<dae::GameObject>();
	//flushObj->AddComponent<VisualEffectFlushComponent>();
	//scene.Add(std::move(flushObj));

	// === Background ===
	{
		auto bg = std::make_unique<dae::GameObject>();
		bg->SetPosition(0, -640);
		bg->SetTexture("space1.png");
		bg->AddComponent<ScrollingBackgroundComponent>(300.f, 1280.f);
		scene.Add(std::move(bg));
	}

	// === Wave Manager ===
	
	std::unique_ptr<dae::GameObject> waveMgrObj = std::make_unique<dae::GameObject>();
	WaveManagerComponent* waveMgrComp = waveMgrObj->AddComponent<WaveManagerComponent>();
	waveMgrComp->Initialize(scene);
	scene.Add(std::move(waveMgrObj));

	

	// === FPS Counter ===
	//{
	//	auto fps = std::make_unique<dae::GameObject>();
	//	fps->AddComponent<FPSCounterComponent>();
	//	fps->AddComponent<dae::TextRendererComponent>("FPS: 0", 2.f, 2.f);
	//	scene.Add(std::move(fps));
	//}

	// === UI Help Text ===
	{
		auto helpText = std::make_unique<dae::GameObject>();
		helpText->AddComponent<dae::TextRendererComponent>("W-D to move", 2.f, 20.f);
		helpText->AddComponent<dae::TextRendererComponent>("J to shoot", 2.f, 40.f);
		scene.Add(std::move(helpText));
	}

	// === UI Elements (Health, Score, Life Icons) ===

	// Health label
	auto healthLabel = std::make_unique<dae::GameObject>();
	healthLabel->AddComponent<dae::TextRendererComponent>("Health:", 500.f, 60.f);

	// Health value
	auto healthUI = std::make_unique<dae::GameObject>();
	healthUI->AddComponent<dae::TextRendererComponent>("3", 560.f, 60.f);

	// Score label
	auto scoreLabel = std::make_unique<dae::GameObject>();
	scoreLabel->AddComponent<dae::TextRendererComponent>("Score:", 500.f, 80.f);

	// Score value
	auto scoreUI = std::make_unique<dae::GameObject>();
	scoreUI->AddComponent<dae::TextRendererComponent>("0", 560.f, 80.f);

	scene.Add(std::move(scoreLabel));
	scene.Add(std::move(healthLabel));

	std::vector<std::unique_ptr<dae::GameObject>> lifeIcons;
	for (size_t i = 0; i < 3; ++i)
	{
		auto icon = std::make_unique<dae::GameObject>();
		icon->SetTexture("ship.png");
		icon->SetPosition(20.f + i * 30.f, 430.f);
		lifeIcons.push_back(std::move(icon));
	}
	// ==Accursy

	auto bulletStats = std::make_unique<BulletStatsManager>();

	// === Player Setup ===
	auto ship = std::make_unique<dae::GameObject>();
	auto* shipPtr = ship.get();

	ship->SetTexture("ship.png");
	ship->SetPosition(300, 400);
	ship->SetTag(ObjectTag::Player);
	ship->AddComponent<dae::HealthComponent>(1); // change later
	ship->AddComponent<dae::ScoreComponent>();
	ship->AddComponent<ColliderComponent>(32.f, 32.f);
	ship->AddComponent<BulletStatsHolderComponent>();

	auto observerComp = ship->AddComponent<dae::ObserverComponent>();

	// Convert lifeIcons unique_ptrs to raw pointers for observer
	std::vector<dae::GameObject*> lifeIconPtrs;
	lifeIconPtrs.reserve(lifeIcons.size());
	for (const auto& icon : lifeIcons)
		lifeIconPtrs.push_back(icon.get());

	observerComp->RegisterObserver(new HealthObserver(shipPtr, healthUI.get(), lifeIconPtrs));
	observerComp->RegisterObserver(new ScoreObserver(scoreUI.get()));
	observerComp->RegisterObserver(new AchievementObserver());

	CollisionSystem::GetInstance().AddGameObject(shipPtr);

	// Add player ship
	scene.Add(std::move(ship));
	scene.SetPlayer(shipPtr);

	// Add UI elements to scene
	scene.Add(std::move(healthUI));
	scene.Add(std::move(scoreUI));
	for (auto& icon : lifeIcons)
	{
		scene.Add(std::move(icon));
	}

	// === Input Binding ===
	constexpr float moveSpeed = 5.0f;
	auto& input = dae::InputManager::GetInstance();

	// Keyboard bindings
	input.BindCommand(SDL_SCANCODE_LEFT, nullptr, std::make_unique<MoveCommand>(shipPtr, glm::vec2{ -1, 0 }, moveSpeed), nullptr, false);
	input.BindCommand(SDL_SCANCODE_RIGHT, nullptr, std::make_unique<MoveCommand>(shipPtr, glm::vec2{ 1, 0 }, moveSpeed), nullptr, false);
	input.BindCommand(SDL_SCANCODE_SPACE, std::make_unique<ShootCommand>(shipPtr), nullptr, nullptr, false);

	// Controller bindings
	input.BindCommand(SDL_CONTROLLER_BUTTON_DPAD_LEFT, nullptr, std::make_unique<MoveCommand>(shipPtr, glm::vec2{ -1, 0 }, moveSpeed), nullptr, true);
	input.BindCommand(SDL_CONTROLLER_BUTTON_DPAD_RIGHT, nullptr, std::make_unique<MoveCommand>(shipPtr, glm::vec2{ 1, 0 }, moveSpeed), nullptr, true);
	input.BindCommand(SDL_CONTROLLER_BUTTON_A, std::make_unique<ShootCommand>(shipPtr), nullptr, nullptr, true);

	// Mute/Unmute Toggle with F2
	input.BindCommand(SDL_SCANCODE_F2, std::make_unique<ToggleMuteCommand>(), nullptr, nullptr, false);

	// Skip wave f1
	input.BindCommand(SDL_SCANCODE_F1, std::make_unique<SkipWaveCommand>(waveMgrComp), nullptr, nullptr, false);



	// === Sound System ===
	service_locator::register_sound_system(std::make_unique<sdl_sound_system>());
	auto& soundSystem = service_locator::get_sound_system();
	soundSystem.addSound(1, "../Data/Sound/laser_default.wav");
	soundSystem.addSound(2, "../Data/Sound/galaga_destroyed.wav");
	soundSystem.addSound(3, "../Data/Sound/bossgalaga_destroyed.wav");



	// === Activate Scene ===
	sceneManager.SetActiveSceneByName("SinglePlayer");
}

void loadMultiplayer()
{
	auto& sceneManager = dae::SceneManager::GetInstance();

	if (sceneManager.HasScene("MultiPlayer"))
		sceneManager.RemoveScene("MultiPlayer");

	auto& scene = sceneManager.CreateScene("MultiPlayer");

	// Collision updater
	{
		//auto collisionUpdater = std::make_unique<dae::GameObject>();
		//collisionUpdater->AddComponent<CollisionSystemUpdaterComponent>();
		//scene.Add(std::move(collisionUpdater));

		InitGame(scene);
		
	}

	// Background
	{
		auto background = std::make_unique<dae::GameObject>();
		background->SetPosition(0, -640);
		background->SetTexture("space1.png");
		background->AddComponent<ScrollingBackgroundComponent>(300.0f, 1280.0f);
		scene.Add(std::move(background));
	}

	// FPS Counter
	{
		auto fpsCounterObject = std::make_unique<dae::GameObject>();
		fpsCounterObject->AddComponent<FPSCounterComponent>();
		fpsCounterObject->AddComponent<dae::TextRendererComponent>("FPS: 0", 2.f, 2.f);
		scene.Add(std::move(fpsCounterObject));
	}

	// --- PLAYER 1 UI ---
	std::vector<std::unique_ptr<dae::GameObject>> p1UIObjects;

	{

		auto p1HealthText = std::make_unique<dae::GameObject>();
		auto* p1HealthTextPtr = p1HealthText.get();
		p1HealthText->AddComponent<dae::TextRendererComponent>("P1 HP: 100", 2.f, 20.f);
		p1UIObjects.push_back(std::move(p1HealthText));

		auto p1ScoreText = std::make_unique<dae::GameObject>();
		auto* p1ScoreTextPtr = p1ScoreText.get();
		p1ScoreText->AddComponent<dae::TextRendererComponent>("P1 Score: 0", 2.f, 40.f);
		p1UIObjects.push_back(std::move(p1ScoreText));

		std::vector<dae::GameObject*> p1LifeIconPtrs;
		for (int i = 0; i < 3; ++i)
		{
			auto icon = std::make_unique<dae::GameObject>();
			icon->SetTexture("ship.png");
			icon->SetPosition(20.f + i * 30.f, 430.f);
			p1LifeIconPtrs.push_back(icon.get());
			p1UIObjects.push_back(std::move(icon));
		}

		for (auto& obj : p1UIObjects)
			scene.Add(std::move(obj));

		// --- PLAYER 1 SHIP ---
		auto ship1 = std::make_unique<dae::GameObject>();
		ship1->SetTexture("ship.png");
		ship1->SetPosition(200, 400);
		ship1->AddComponent<dae::HealthComponent>(4);
		ship1->AddComponent<dae::ScoreComponent>();
		ship1->AddComponent<ColliderComponent>(32.f, 32.f);
		ship1->SetTag(ObjectTag::Player);

		auto p1Observer = ship1->AddComponent<dae::ObserverComponent>();
		p1Observer->RegisterObserver(new HealthObserver(ship1.get(), p1HealthTextPtr, p1LifeIconPtrs));

		p1Observer->RegisterObserver(new ScoreObserver(p1ScoreTextPtr));
		p1Observer->RegisterObserver(new AchievementObserver());

		CollisionSystem::GetInstance().AddGameObject(ship1.get());

		dae::GameObject* ship1Ptr = ship1.get();
		scene.Add(std::move(ship1));

		// --- PLAYER 2 UI ---
		std::vector<std::unique_ptr<dae::GameObject>> p2UIObjects;

		
			auto p2HealthText = std::make_unique<dae::GameObject>();
			p2HealthText->AddComponent<dae::TextRendererComponent>("P2 HP: 100", 500.f, 20.f);
			p2UIObjects.push_back(std::move(p2HealthText));

			auto p2ScoreText = std::make_unique<dae::GameObject>();
			p2ScoreText->AddComponent<dae::TextRendererComponent>("P2 Score: 0", 500.f, 40.f);
			p2UIObjects.push_back(std::move(p2ScoreText));

			std::vector<std::unique_ptr<dae::GameObject>> p2LifeIcons;
			for (int i = 0; i < 3; ++i)
			{
				auto icon = std::make_unique<dae::GameObject>();
				icon->SetTexture("ship.png");
				icon->SetPosition(590.f - i * 30.f, 430.f);
				p2LifeIcons.push_back(std::move(icon));
			}

			for (auto& icon : p2LifeIcons)
				p2UIObjects.push_back(std::move(icon));

			// Raw pointers for observers (extract BEFORE moving to scene)
			dae::GameObject* p2HealthTextPtr = p2UIObjects[0].get();
			dae::GameObject* p2ScoreTextPtr = p2UIObjects[1].get();
			std::vector<dae::GameObject*> p2LifeIconPtrs;
			for (size_t i = 2; i < p2UIObjects.size(); ++i)
				p2LifeIconPtrs.push_back(p2UIObjects[i].get());

			// Add all P2 UI to scene
			for (auto& obj : p2UIObjects)
				scene.Add(std::move(obj));


			// --- PLAYER 2 SHIP ---
			auto ship2 = std::make_unique<dae::GameObject>();
			ship2->SetTexture("ship.png");
			ship2->SetPosition(400, 400);
			ship2->AddComponent<dae::HealthComponent>(4);
			ship2->AddComponent<dae::ScoreComponent>();
			ship2->AddComponent<ColliderComponent>(32.f, 32.f);
			ship2->SetTag(ObjectTag::Player);

			auto p2Observer = ship2->AddComponent<dae::ObserverComponent>();
			p2Observer->RegisterObserver(new HealthObserver(ship2.get(), p2HealthTextPtr, p2LifeIconPtrs));
			p2Observer->RegisterObserver(new ScoreObserver(p2ScoreTextPtr));
			p2Observer->RegisterObserver(new AchievementObserver());

			CollisionSystem::GetInstance().AddGameObject(ship2.get());

			dae::GameObject* ship2Ptr = ship2.get();
			scene.Add(std::move(ship2));

			// Input manager bindings
			auto& input = dae::InputManager::GetInstance();
			constexpr float moveSpeed = 5.0f;

			// Player 1 Keyboard
			input.BindCommand(SDL_SCANCODE_LEFT, nullptr, std::make_unique<MoveCommand>(ship1Ptr, glm::vec2{ -1, 0 }, moveSpeed), nullptr, false);
			input.BindCommand(SDL_SCANCODE_RIGHT, nullptr, std::make_unique<MoveCommand>(ship1Ptr, glm::vec2{ 1, 0 }, moveSpeed), nullptr, false);
			input.BindCommand(SDL_SCANCODE_SPACE, std::make_unique<ShootCommand>(ship1Ptr), nullptr, nullptr, false);

			// Player 2 Controller
			input.BindCommand(SDL_CONTROLLER_BUTTON_DPAD_LEFT, nullptr, std::make_unique<MoveCommand>(ship2Ptr, glm::vec2{ -1, 0 }, moveSpeed), nullptr, true);
			input.BindCommand(SDL_CONTROLLER_BUTTON_DPAD_RIGHT, nullptr, std::make_unique<MoveCommand>(ship2Ptr, glm::vec2{ 1, 0 }, moveSpeed), nullptr, true);
			input.BindCommand(SDL_CONTROLLER_BUTTON_A, std::make_unique<ShootCommand>(ship2Ptr), nullptr, nullptr, true);

			// Mute/Unmute Toggle with F2
			input.BindCommand(SDL_SCANCODE_F2, std::make_unique<ToggleMuteCommand>(), nullptr, nullptr, false);

			// Sounds
			service_locator::register_sound_system(std::make_unique<sdl_sound_system>());
			auto& soundSystem = service_locator::get_sound_system();
			soundSystem.addSound(1, "../Data/Sound/laser_default.wav");
			soundSystem.addSound(2, "../Data/Sound/galaga_destroyed.wav");
			soundSystem.addSound(3, "../Data/Sound/bossgalaga_destroyed.wav");

			// Wave manager
			auto waveManagerObject = std::make_unique<dae::GameObject>();
			auto* waveManager = waveManagerObject->AddComponent<WaveManagerComponent>();
			waveManager->Initialize(scene);
			scene.Add(std::move(waveManagerObject));

			// Set player 1 as main player (optional)
			scene.SetPlayer(ship1Ptr);

			// Activate the scene
			sceneManager.SetActiveSceneByName("MultiPlayer");
		
	}
}

void loadVersus()
{
	auto& sceneManager = dae::SceneManager::GetInstance();

	// Remove old scene if it exists
	if (sceneManager.HasScene("Versus"))
		sceneManager.RemoveScene("Versus");

	// Create the new scene
	auto& scene = sceneManager.CreateScene("Versus");

	// === Core Systems ===
	InitGame(scene);

	// === Background ===
	{
		auto bg = std::make_unique<dae::GameObject>();
		bg->SetPosition(0, -640);
		bg->SetTexture("space1.png");
		bg->AddComponent<ScrollingBackgroundComponent>(300.f, 1280.f);
		scene.Add(std::move(bg));
	}

	// === FPS Counter ===
	{
		auto fps = std::make_unique<dae::GameObject>();
		fps->AddComponent<FPSCounterComponent>();
		fps->AddComponent<dae::TextRendererComponent>("FPS: 0", 2.f, 2.f);
		scene.Add(std::move(fps));
	}

	// === UI Help Text ===
	{
		auto helpText = std::make_unique<dae::GameObject>();
		helpText->AddComponent<dae::TextRendererComponent>("WASD to move", 2.f, 20.f);
		helpText->AddComponent<dae::TextRendererComponent>("J to shoot", 2.f, 40.f);
		scene.Add(std::move(helpText));
	}

	// === UI Elements (Health, Score, Life Icons) ===
	std::unique_ptr<dae::GameObject> healthUI, scoreUI;
	std::vector<std::unique_ptr<dae::GameObject>> lifeIcons;

	healthUI = std::make_unique<dae::GameObject>();
	healthUI->AddComponent<dae::TextRendererComponent>("100", 560.f, 60.f);

	scoreUI = std::make_unique<dae::GameObject>();
	scoreUI->AddComponent<dae::TextRendererComponent>("0", 560.f, 80.f);

	for (size_t i = 0; i < 3; ++i)
	{
		auto icon = std::make_unique<dae::GameObject>();
		icon->SetTexture("ship.png");
		icon->SetPosition(20.f + i * 30.f, 430.f);
		lifeIcons.push_back(std::move(icon));
	}

	// === Player 1 ===
	dae::GameObject* p1Ptr = nullptr;
	{
		auto player1 = std::make_unique<dae::GameObject>();
		p1Ptr = player1.get();

		player1->SetTexture("ship.png");
		player1->SetPosition(400, 400);
		player1->SetTag(ObjectTag::Player);

		player1->AddComponent<dae::HealthComponent>(4);
		player1->AddComponent<dae::ScoreComponent>();
		player1->AddComponent<ColliderComponent>(32.f, 32.f);

		auto observerComp = player1->AddComponent<dae::ObserverComponent>();

		std::vector<dae::GameObject*> lifeIconPtrs;
		lifeIconPtrs.reserve(lifeIcons.size());
		for (const auto& icon : lifeIcons)
			lifeIconPtrs.push_back(icon.get());

		observerComp->RegisterObserver(new HealthObserver(p1Ptr, healthUI.get(), lifeIconPtrs));
		observerComp->RegisterObserver(new ScoreObserver(scoreUI.get()));
		observerComp->RegisterObserver(new AchievementObserver());

		CollisionSystem::GetInstance().AddGameObject(p1Ptr);
		scene.SetPlayer(p1Ptr);
		scene.Add(std::move(player1));
	}

	// Add UI to scene
	scene.Add(std::move(healthUI));
	scene.Add(std::move(scoreUI));
	for (auto& icon : lifeIcons)
		scene.Add(std::move(icon));

	// === Player 2 ===
	{
		auto player2 = std::make_unique<dae::GameObject>();
		auto* p2Ptr = player2.get();

		auto* sprite = player2->AddComponent<dae::SpriteSheetComponent>("Baddie1-Idle.png", 16, 16, 2, 0.9f);
		sprite->SetScale(2.0f);
		player2->SetPosition(400, 100);
		player2->SetTag(ObjectTag::Enemy);

		player2->AddComponent<dae::HealthComponent>(4);
		player2->AddComponent<dae::ScoreComponent>();
		player2->AddComponent<ColliderComponent>(32.f, 32.f);
		player2->AddComponent<dae::ObserverComponent>();
		player2->AddComponent<PlayerBeamAttackComponent>();

		CollisionSystem::GetInstance().AddGameObject(p2Ptr);
		scene.Add(std::move(player2));

		// === Input Binding: Player 2 (Controller) ===
		constexpr float enemySpeed = 2.f;
		auto& input = dae::InputManager::GetInstance();
		input.BindCommand(SDL_CONTROLLER_BUTTON_DPAD_LEFT, nullptr, std::make_unique<MoveCommand>(p2Ptr, glm::vec2{ -0.3f, 0.f }, enemySpeed), nullptr, true);
		input.BindCommand(SDL_CONTROLLER_BUTTON_DPAD_RIGHT, nullptr, std::make_unique<MoveCommand>(p2Ptr, glm::vec2{ 0.3f, 0.f }, enemySpeed), nullptr, true);
		input.BindCommand(SDL_CONTROLLER_BUTTON_DPAD_UP, nullptr, std::make_unique<MoveCommand>(p2Ptr, glm::vec2{ 0.f, -0.3f }, enemySpeed), nullptr, true);
		input.BindCommand(SDL_CONTROLLER_BUTTON_DPAD_DOWN, nullptr, std::make_unique<MoveCommand>(p2Ptr, glm::vec2{ 0.f, 0.3f }, enemySpeed), nullptr, true);
		input.BindCommand(SDL_CONTROLLER_BUTTON_A, nullptr, std::make_unique<TriggerBeamCommand>(p2Ptr, p1Ptr), nullptr, true);
	}

	// === Input Binding: Player 1 (Keyboard) ===
	{
		constexpr float moveSpeed = 5.0f;
		auto& input = dae::InputManager::GetInstance();

		input.BindCommand(SDL_SCANCODE_A, nullptr, std::make_unique<MoveCommand>(p1Ptr, glm::vec2{ -1, 0 }, moveSpeed), nullptr, false);
		input.BindCommand(SDL_SCANCODE_D, nullptr, std::make_unique<MoveCommand>(p1Ptr, glm::vec2{ 1, 0 }, moveSpeed), nullptr, false);
		input.BindCommand(SDL_SCANCODE_W, nullptr, std::make_unique<MoveCommand>(p1Ptr, glm::vec2{ 0, -1 }, moveSpeed), nullptr, false);
		input.BindCommand(SDL_SCANCODE_S, nullptr, std::make_unique<MoveCommand>(p1Ptr, glm::vec2{ 0, 1 }, moveSpeed), nullptr, false);
		input.BindCommand(SDL_SCANCODE_J, std::make_unique<ShootCommand>(p1Ptr), nullptr, nullptr, false);
	}

	// === Sound System ===
	{
		service_locator::register_sound_system(std::make_unique<sdl_sound_system>());
		auto& soundSystem = service_locator::get_sound_system();
		soundSystem.addSound(1, "../Data/Sound/laser_default.wav");
		soundSystem.addSound(2, "../Data/Sound/galaga_destroyed.wav");
		soundSystem.addSound(3, "../Data/Sound/bossgalaga_destroyed.wav");
	}

	// === Activate Scene ===
	sceneManager.SetActiveSceneByName("Versus");
}

void loadStartMenu()
{
	auto& sceneManager = dae::SceneManager::GetInstance();
	if (sceneManager.HasScene("StartMenu"))
		sceneManager.RemoveScene("StartMenu");

	auto& scene = sceneManager.CreateScene("StartMenu");

	//GalagaLogo.png
	auto logo = std::make_unique<dae::GameObject>();
	logo->SetPosition(180, 70);
	auto* sprite = logo->AddComponent<SpriteSheetComponent>("GalagaLogo.png", 590, 253, 3, 0.2f);
	sprite->SetScale(0.5f);

	scene.Add(std::move(logo));
	//logo->SetTexture("GalagaLogo.png");

	//logo->SetTexture("GalagaLogo.png");

	// Create the menu GameObject with MenuSelectorComponent
	auto menuGO = std::make_unique<dae::GameObject>();
	auto menuSelector = menuGO->AddComponent<MenuSelectorComponent>();

	// Create option 1
	auto option1 = std::make_unique<dae::GameObject>();
	option1->AddComponent<dae::TextRendererComponent>("Single Player", 200.f, 200.f);
	auto option1Ptr = option1.get();

	// Create option 2
	auto option2 = std::make_unique<dae::GameObject>();
	option2->AddComponent<dae::TextRendererComponent>("Multi Player", 200.f, 250.f);
	auto option2Ptr = option2.get();

	// Create option 3 - Load Verses (moved above Quit)
	auto option3 = std::make_unique<dae::GameObject>();
	option3->AddComponent<dae::TextRendererComponent>("Load Verses", 200.f, 300.f);
	auto option3Ptr = option3.get();

	// Create option 4 - Quit (moved down)
	auto option4 = std::make_unique<dae::GameObject>();
	option4->AddComponent<dae::TextRendererComponent>("Quit", 200.f, 350.f);
	auto option4Ptr = option4.get();

	// Add all options to the scene (transferring ownership)
	scene.Add(std::move(option1));
	scene.Add(std::move(option2));
	scene.Add(std::move(option3));
	scene.Add(std::move(option4));

	// Register options with their callbacks
	menuSelector->AddOption(option1Ptr, []() {
		loadSinglePlayer();
		printf("Start Game selected! Switching to Singleplayer scene...\n");
		});
	menuSelector->AddOption(option2Ptr, []() {
		loadMultiplayer();
		dae::SceneManager::GetInstance().SetActiveSceneByName("MultiPlayer");
		printf("Start Game selected! Switching to MultiPlayer scene...\n");
		});
	menuSelector->AddOption(option3Ptr, []() {
		loadVersus();
		printf("Load Verses selected! Switching to Verses scene...\n");
		});
	menuSelector->AddOption(option4Ptr, []() {
		printf("Quit selected!\n");
		SDL_Event quitEvent{};
		quitEvent.type = SDL_QUIT;
		SDL_PushEvent(&quitEvent);
		});

	// Add the menu GameObject itself
	scene.Add(std::move(menuGO));

	// Activate the StartMenu scene
	sceneManager.SetActiveSceneByName("StartMenu");
}

void loadGameOver(int score, float accuracy)
{
	auto& sceneManager = dae::SceneManager::GetInstance();
	auto& scene = sceneManager.CreateScene("GameOver");

	dae::InputManager::GetInstance().ClearBindings();
	// --- Text: Game Over ---
	{
		auto gameOverText = std::make_unique<dae::GameObject>();
		gameOverText->AddComponent<dae::TextRendererComponent>("Game Over", 100.f, 150.f);
		scene.Add(std::move(gameOverText));
	}

	// --- Text: Score ---
	{
		auto scoreText = std::make_unique<dae::GameObject>();
		scoreText->AddComponent<dae::TextRendererComponent>("Score: " + std::to_string(score), 200.f, 200.f);
		scene.Add(std::move(scoreText));
	}

	// --- Text: Accuracy ---
	{
		auto accuracyText = std::make_unique<dae::GameObject>();
		std::string accuracyStr = "Accuracy: " + std::to_string(accuracy) + "%";
		accuracyText->AddComponent<dae::TextRendererComponent>(accuracyStr, 100.f, 230.f);
		scene.Add(std::move(accuracyText));
	}

	// --- Initials Input ---
	dae::GameObject* initialsGO = nullptr;
	InitialsInputComponent* initialsInput = nullptr;
	{
		auto go = std::make_unique<dae::GameObject>();
		initialsInput = go->AddComponent<InitialsInputComponent>();

		// Positioning inside InitialsInputComponent::UpdateText should show the initials text visibly.
		// If you want to specify position here, you could add a TextRendererComponent with coords or modify UpdateText.

		initialsGO = go.get();
		scene.Add(std::move(go));
	}

	// Capture scene pointer for use in the callback (safe beyond function scope)
	dae::Scene* scenePtr = &scene;

	initialsInput->SetConfirmCallback([scenePtr, score, accuracy](const std::string& initials)
		{
			auto& scene = *scenePtr;

			// Add the new highscore with entered initials
			HighscoreEntry entry{ initials, score, accuracy };
			ServiceLocator::GetHighscoreManager().AddHighscore(entry);
			ServiceLocator::GetHighscoreManager().Save();

			// Add highscore list display
			const auto& highscores = ServiceLocator::GetHighscoreManager().GetHighscores();
			float hsX = 400.f;  // position to the right of existing texts
			float hsY = 150.f;

			{
				auto hsTitle = std::make_unique<dae::GameObject>();
				hsTitle->AddComponent<dae::TextRendererComponent>("Highscores:", hsX, hsY);
				scene.Add(std::move(hsTitle));
			}

			hsY += 30.f;
			for (const auto& hs : highscores)
			{
				auto hsText = std::make_unique<dae::GameObject>();
				std::string text = hs.initials + " - " + std::to_string(hs.score) + " (" + std::to_string(hs.accuracy) + "%)";
				hsText->AddComponent<dae::TextRendererComponent>(text, hsX, hsY);
				hsY += 25.f;
				scene.Add(std::move(hsText));
			}

			// Add menu with Quit option
			{
				auto menuGO = std::make_unique<dae::GameObject>();
				auto menuSelector = menuGO->AddComponent<MenuSelectorComponent>();

				auto quitOption = std::make_unique<dae::GameObject>();
				quitOption->AddComponent<dae::TextRendererComponent>("Quit", 100.f, 420.f);
				dae::GameObject* quitOptionPtr = quitOption.get();

				scene.Add(std::move(quitOption));

				menuSelector->AddOption(quitOptionPtr, []()
					{
						SDL_Event quitEvent{};
						quitEvent.type = SDL_QUIT;
						SDL_PushEvent(&quitEvent);
					});

				scene.Add(std::move(menuGO));
			}

			// Optionally clear input bindings now that we're on the menu
			dae::InputManager::GetInstance().ClearBindings();
		});

	// Activate scene last
	sceneManager.SetActiveScene(&scene);
}










