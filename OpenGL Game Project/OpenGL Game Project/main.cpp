// Linker codes: /ignore:4099 /ignore:4098 ARE IGNORED!!!!

#include <iostream>
#include <vector>
#include <filesystem>
#include <string>
#include <fstream>
#include <sstream>
#include <chrono>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <ft2build.h>
#include FT_FREETYPE_H

#define STB_IMAGE_IMPLEMENTATION
#include "STB/stb_image.h"
#include "Display.hpp"
#include "Shader.hpp"
#include "Sprite.hpp"
#include "Text.hpp"
#include "Registry.hpp"
#include "RectangleShape.hpp"
#include "Button.hpp"
#include "UI.hpp"
#include "LevelManager.hpp"
#include "BackgroundEffect.hpp"
#include "WinEffect.hpp"
#include "ExitPopUp.hpp"
#include "Mouse.hpp"
#include "Keyboard.hpp"
#include "OptionsPopUp.hpp"
#include "CreditsPopUp.hpp"

using namespace std;

void PreviousLevelButtonCallback()
{
	char min = 0, max = 2;
	Registry::LevelNumber = std::clamp(--Registry::LevelNumber, min, max);
	Registry::LevelManagerInstance->LoadLevel(Registry::LevelNumber);

	delete Registry::ExitPopUpInstance;
	Registry::ExitPopUpInstance = nullptr;

	delete Registry::OptionsPopUpInstance;
	Registry::OptionsPopUpInstance = nullptr;

	delete Registry::CreditsPopUpInstance;
	Registry::CreditsPopUpInstance = nullptr;
}

void NextLevelButtonCallback()
{
	char min = 0, max = 2;
	Registry::LevelNumber = std::clamp(++Registry::LevelNumber, min, max);
	Registry::LevelManagerInstance->LoadLevel(Registry::LevelNumber);

	delete Registry::ExitPopUpInstance;
	Registry::ExitPopUpInstance = nullptr;

	delete Registry::OptionsPopUpInstance;
	Registry::OptionsPopUpInstance = nullptr;

	delete Registry::CreditsPopUpInstance;
	Registry::CreditsPopUpInstance = nullptr;
}

void ResetButtonCalback()
{
	Registry::NumberOfMoves[Registry::LevelNumber] = 0;
	Registry::LevelManagerInstance->LoadLevel(Registry::LevelNumber, true);

	delete Registry::ExitPopUpInstance;
	Registry::ExitPopUpInstance = nullptr;

	delete Registry::OptionsPopUpInstance;
	Registry::OptionsPopUpInstance = nullptr;

	delete Registry::CreditsPopUpInstance;
	Registry::CreditsPopUpInstance = nullptr;
}

void UndoButtonCallback()
{
	Registry::LevelManagerInstance->UndoMove();

	delete Registry::ExitPopUpInstance;
	Registry::ExitPopUpInstance = nullptr;

	delete Registry::OptionsPopUpInstance;
	Registry::OptionsPopUpInstance = nullptr;

	delete Registry::CreditsPopUpInstance;
	Registry::CreditsPopUpInstance = nullptr;
}

void OptionsButtonCallback()
{
	delete Registry::CreditsPopUpInstance;
	Registry::CreditsPopUpInstance = nullptr;

	delete Registry::ExitPopUpInstance;
	Registry::ExitPopUpInstance = nullptr;

	if (Registry::OptionsPopUpInstance == nullptr)
	{
		Registry::OptionsPopUpInstance = new OptionsPopUp();
	}
}

void CreditsButtonCallback()
{
	delete Registry::OptionsPopUpInstance;
	Registry::OptionsPopUpInstance = nullptr;

	delete Registry::ExitPopUpInstance;
	Registry::ExitPopUpInstance = nullptr;

	if (Registry::CreditsPopUpInstance == nullptr)
	{
		Registry::CreditsPopUpInstance = new CreditsPopUp();
	}
}

void ExitButtonCallback()
{
	delete Registry::CreditsPopUpInstance;
	Registry::CreditsPopUpInstance = nullptr;

	delete Registry::OptionsPopUpInstance;
	Registry::OptionsPopUpInstance = nullptr;

	if (Registry::ExitPopUpInstance == nullptr)
	{
		Registry::ExitPopUpInstance = new ExitPopUp();
	}
}

int main()
{
	Registry::DisplayInstance = new Display();
	Registry::MouseInstance = new Mouse();
	Registry::LevelManagerInstance = new LevelManager();
	Registry::KeyboardInstance = new Keyboard();

	if (std::filesystem::exists("saved/config.txt"))
	{
		std::ifstream file("saved/config.txt");

		std::string line;

		if (file.is_open())
		{
			while (std::getline(file, line))
			{
				std::istringstream iss(line);
				std::string key;
				if (std::getline(iss, key, '='))
				{
					std::string value;
					if (std::getline(iss, value))
					{
						if (key == "Registry::NumberOfMoves[0]")
						{
							Registry::NumberOfMoves[0] = std::stoi(value);
						}
						else if (key == "Registry::NumberOfMoves[1]")
						{
							Registry::NumberOfMoves[1] = std::stoi(value);
						}
						else if (key == "Registry::NumberOfMoves[2]")
						{
							Registry::NumberOfMoves[2] = std::stoi(value);
						}
						else if (key == "Registry::LevelsCompleted[0]")
						{
							Registry::LevelsCompleted[0] = value == "true";
						}
						else if (key == "Registry::LevelsCompleted[1]")
						{
							Registry::LevelsCompleted[1] = value == "true";
						}
						else if (key == "Registry::LevelsCompleted[2]")
						{
							Registry::LevelsCompleted[2] = value == "true";
						}
					}
				}
			}
			file.close();
		}
		else
		{
			std::cout << "Could not open config file for reading!" << std::endl;
		}
	}

	unsigned int Size[] = { 0, 0 };
	Registry::DisplayInstance->Create(Size, { .Caption = "Sokoban (ILA)" });

	float WindowFillColor[] = { 0.0f, 0.0f, 0.0f };
	Registry::DisplayInstance->SetClearColor(WindowFillColor);

	Registry::GenericShaderInstance = new Shader("shader/Generic");
	Registry::TextShaderInstance = new Shader("shader/Text");
	Registry::TilemapShaderInstance = new Shader("shader/Tilemap");
	Registry::ParticleShaderInstance = new Shader("shader/Particle");

	BackgroundEffect* BackgroundEffectInstance = new BackgroundEffect();

	UI* GameUI = new UI();

	Registry::LevelManagerInstance->LoadLevel(Registry::LevelNumber);

	while (!Registry::DisplayInstance->WindowShouldClose())
	{
		auto FrameStart = std::chrono::high_resolution_clock::now();

		Registry::DisplayInstance->UpdateSharedProjections();
		Registry::DisplayInstance->Clear();

		BackgroundEffectInstance->Render();

		GameUI->Render();

		GameUI->Compute(
			PreviousLevelButtonCallback,
			NextLevelButtonCallback,
			ResetButtonCalback,
			UndoButtonCallback,
			OptionsButtonCallback,
			CreditsButtonCallback,
			ExitButtonCallback);

		Registry::LevelManagerInstance->Compute();

		Registry::LevelManagerInstance->Render();

		if (Registry::WinEffectInstance != nullptr && Registry::WinEffectInstance->Render())
		{
			delete Registry::WinEffectInstance;
			Registry::WinEffectInstance = nullptr;
		}

		if (Registry::ExitPopUpInstance != nullptr)
		{
			Registry::ExitPopUpInstance->Compute();
		}

		if (Registry::ExitPopUpInstance != nullptr)
		{
			Registry::ExitPopUpInstance->Render();
		}

		if (Registry::OptionsPopUpInstance != nullptr)
		{
			Registry::OptionsPopUpInstance->Compute();
		}

		if (Registry::OptionsPopUpInstance != nullptr)
		{
			Registry::OptionsPopUpInstance->Render();
		}

		if (Registry::CreditsPopUpInstance != nullptr)
		{
			Registry::CreditsPopUpInstance->Compute();
		}

		if (Registry::CreditsPopUpInstance != nullptr)
		{
			Registry::CreditsPopUpInstance->Render();
		}

		Registry::DisplayInstance->Refresh();
		auto FrameEnd = std::chrono::high_resolution_clock::now();
		Registry::DeltaTime = std::chrono::duration<float>(FrameEnd - FrameStart).count();
	}

	std::string config;
	config += "Registry::NumberOfMoves[0]=" + std::to_string(Registry::NumberOfMoves[0]) + "\n";
	config += "Registry::NumberOfMoves[1]=" + std::to_string(Registry::NumberOfMoves[1]) + "\n";
	config += "Registry::NumberOfMoves[2]=" + std::to_string(Registry::NumberOfMoves[2]) + "\n";
	config += "Registry::LevelsCompleted[0]=" + std::string(Registry::LevelsCompleted[0] ? "true" : "false") + "\n";
	config += "Registry::LevelsCompleted[1]=" + std::string(Registry::LevelsCompleted[1] ? "true" : "false") + "\n";
	config += "Registry::LevelsCompleted[2]=" + std::string(Registry::LevelsCompleted[2] ? "true" : "false") + "\n";

	std::ofstream file("saved/config.txt");
	if (file.is_open())
	{
		file << config;
		file.close();
	}
	else
	{
		std::cout << "Could not open config file for writing!" << std::endl;
	}

	delete Registry::GenericShaderInstance;
	delete Registry::TextShaderInstance;
	delete Registry::TilemapShaderInstance;
	Registry::GenericShaderInstance = nullptr;
	Registry::TextShaderInstance = nullptr;
	Registry::TilemapShaderInstance = nullptr;

	delete BackgroundEffectInstance;
	BackgroundEffectInstance = nullptr;

	delete GameUI;
	GameUI = nullptr;

	delete Registry::LevelManagerInstance;
	Registry::LevelManagerInstance = nullptr;

	delete Registry::KeyboardInstance;
	Registry::KeyboardInstance = nullptr;

	delete Registry::MouseInstance;
	Registry::MouseInstance = nullptr;

	delete Registry::DisplayInstance;
	Registry::DisplayInstance = nullptr;

	return 0;
}

// IRLA&J