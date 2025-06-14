#pragma once
#include "Minigin.h"
#include "Sceneloaders.h"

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
