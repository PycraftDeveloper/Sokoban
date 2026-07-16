#include <filesystem>
#include <iostream>
#include <fstream>

#include "LevelManager.hpp"
#include "Sprite.hpp"
#include "PlayerSprite.hpp"
#include "Display.hpp"
#include "WinEffect.hpp"
#include "Text.hpp"

std::string LoadFile(std::string file_path) {
	std::ifstream file(file_path);
	std::string file_contents = std::string((std::istreambuf_iterator<char>(file)), {});
	file_contents.erase(std::remove_if(file_contents.begin(), file_contents.end(), ::isspace), file_contents.end());
	return file_contents;
}

LevelManager::~LevelManager() {
	if (LevelOpen) {
		SaveLevel(CurrentLevelID);
	}

	for (unsigned int i = 0; i < LevelTiles.size(); i++) {
		delete LevelTiles[i];
		LevelTiles[i] = nullptr;
	}

	for (unsigned int i = 0; i < GoalTiles.size(); i++) {
		delete GoalTiles[i];
		GoalTiles[i] = nullptr;
	}

	for (unsigned int i = 0; i < CrateTiles.size(); i++) {
		delete CrateTiles[i];
		CrateTiles[i] = nullptr;
	}

	LevelTiles.clear();
	GoalTiles.clear();
	CrateTiles.clear();

	delete PlayerTile;
	PlayerTile = nullptr;
}

void LevelManager::SaveLevel(char LevelID) {
	std::string SaveData(MapTileSize * MapTileSize, Constants::FILE_NULL_TILE);

	float StartX = 520;
	float StartY = 160;
	float Size = 55 * (8.0f / MapTileSize);

	for (unsigned int i = 0; i < CrateTiles.size(); i++) {
		float x = CrateTiles[i]->Get_X_Position();
		float y = CrateTiles[i]->Get_Y_Position();

		int column = (x - (StartX + Size)) / (Size * 2);
		int row = (y - (StartY + Size)) / (Size * 2);

		int index = row * MapTileSize + column;

		SaveData[index] = Constants::FILE_CRATE_TILE;
	}

	{
		float x = PlayerTile->Get_X_Position();
		float y = PlayerTile->Get_Y_Position();

		int column = (x - (StartX + Size)) / (Size * 2);
		int row = (y - (StartY + Size)) / (Size * 2);

		int index = row * MapTileSize + column;

		SaveData[index] = Constants::FILE_PLAYER_TILE;
	}

	std::string FormattedData;

	for (int row = 0; row < MapTileSize; row++) {
		FormattedData += SaveData.substr(row * MapTileSize, MapTileSize);
		FormattedData += "\n";
	}

	std::string FilePath;

	if (LevelID == Constants::LEVEL_ONE) {
		FilePath = "saved/LevelOne/objects.txt";
		std::filesystem::create_directories("saved/LevelOne");
	}
	else if (LevelID == Constants::LEVEL_TWO) {
		FilePath = "saved/LevelTwo/objects.txt";
		std::filesystem::create_directories("saved/LevelTwo");
	}
	else {
		FilePath = "saved/LevelThree/objects.txt";
		std::filesystem::create_directories("saved/LevelThree");
	}

	std::ofstream file(FilePath);
	if (file.is_open()) {
		file << FormattedData;
		file.close();
	}
	else {
		std::cout << "Could not open config file for writing!" << std::endl;
	}
}

void LevelManager::LoadLevel(char LevelID, bool Reset) {
	if (LevelOpen) {
		SaveLevel(CurrentLevelID);
	}

	CurrentLevelID = LevelID;

	for (unsigned int i = 0; i < LevelTiles.size(); i++) {
		delete LevelTiles[i];
		LevelTiles[i] = nullptr;
	}

	for (unsigned int i = 0; i < GoalTiles.size(); i++) {
		delete GoalTiles[i];
		GoalTiles[i] = nullptr;
	}

	for (unsigned int i = 0; i < CrateTiles.size(); i++) {
		delete CrateTiles[i];
		CrateTiles[i] = nullptr;
	}

	LevelTiles.clear();
	GoalTiles.clear();
	CrateTiles.clear();

	std::string LevelData;
	std::string GoalData;
	std::string ObjectData;

	if (LevelID == Constants::LEVEL_ONE) {
		LevelData = LoadFile("levels/LevelOne/level.txt");
		GoalData = LoadFile("levels/LevelOne/goals.txt");

		if (!Reset && std::filesystem::exists("saved/LevelOne/objects.txt")) {
			ObjectData = LoadFile("saved/LevelOne/objects.txt");
		}
		else {
			ObjectData = LoadFile("levels/LevelOne/objects.txt");
		}
		MapTileSize = 8; // 8 by 8 grid (will be square)
	}
	else if (LevelID == Constants::LEVEL_TWO) {
		LevelData = LoadFile("levels/LevelTwo/level.txt");
		GoalData = LoadFile("levels/LevelTwo/goals.txt");

		if (!Reset && std::filesystem::exists("saved/LevelTwo/objects.txt")) {
			ObjectData = LoadFile("saved/LevelTwo/objects.txt");
		}
		else {
			ObjectData = LoadFile("levels/LevelTwo/objects.txt");
		}
		MapTileSize = 10;
	}
	else {
		LevelData = LoadFile("levels/LevelThree/level.txt");
		GoalData = LoadFile("levels/LevelThree/goals.txt");

		if (!Reset && std::filesystem::exists("saved/LevelThree/objects.txt")) {
			ObjectData = LoadFile("saved/LevelThree/objects.txt");
		}
		else {
			ObjectData = LoadFile("levels/LevelThree/objects.txt");
		}
		MapTileSize = 8;
	}

	if (LevelData.length() != pow(MapTileSize, 2)) {
		std::cout << "Level data length mismatch! Should be: " << pow(MapTileSize, 2) << ", not: " << LevelData.length() << std::endl;
		throw std::runtime_error("Level data length mismatch!");
	}

	if (GoalData.length() != pow(MapTileSize, 2)) {
		std::cout << "Goal data length mismatch! Should be: " << pow(MapTileSize, 2) << ", not: " << GoalData.length() << std::endl;
		throw std::runtime_error("Goal data length mismatch!");
	}

	if (ObjectData.length() != pow(MapTileSize, 2)) {
		std::cout << "Objects data length mismatch! Should be: " << pow(MapTileSize, 2) << ", not: " << ObjectData.length() << std::endl;
		throw std::runtime_error("Objects data length mismatch!");
	}

	float StartPos[2] = { 520, 160 };
	float Size = 55 * (8.0f / MapTileSize);

	float xPos = StartPos[0];
	float yPos = StartPos[1];
	for (unsigned int i = 0; i < pow(MapTileSize, 2); i++) {
		if (LevelData[i] != Constants::FILE_NULL_TILE) {
			LevelTiles.push_back(new Sprite());
			LevelTiles.back()->SetSize(Size);

			if (LevelData[i] == Constants::FILE_WALL_TILE) {
				LevelTiles.back()->SetTileID(Constants::WALL_TILE);
			}
			else {
				LevelTiles.back()->SetTileID(Constants::BACKGROUND_TILE);
			}

			float Position[2] = { xPos + Size, yPos + Size };
			LevelTiles.back()->SetCenter(Position);
		}

		if (GoalData[i] != Constants::FILE_NULL_TILE) {
			GoalTiles.push_back(new Sprite());
			GoalTiles.back()->SetSize(Size);

			GoalTiles.back()->SetTileID(Constants::GOAL_TILE);

			float Position[2] = { xPos + Size, yPos + Size };
			GoalTiles.back()->SetCenter(Position);
		}

		if (ObjectData[i] == Constants::FILE_CRATE_TILE) {
			CrateTiles.push_back(new Sprite());
			CrateTiles.back()->SetSize(Size);

			CrateTiles.back()->SetTileID(Constants::CRATE_TILE);

			float Position[2] = { xPos + Size, yPos + Size };
			CrateTiles.back()->SetCenter(Position);
		}
		else if (ObjectData[i] == Constants::FILE_PLAYER_TILE) {
			PlayerTile = new PlayerSprite();
			PlayerTile->SetSize(Size);

			float Position[2] = { xPos + Size, yPos + Size };
			PlayerTile->SetCenter(Position);
		}

		xPos += Size * 2;
		if (i % MapTileSize == MapTileSize - 1) {
			xPos = StartPos[0];
			yPos += Size * 2;
		}
	}

	LevelOpen = true;
}

void LevelManager::Compute() {
	int ObjectivesMet = 0;
	for (unsigned int i = 0; i < CrateTiles.size(); i++) {
		bool overlap = false;
		for (unsigned int j = 0; j < GoalTiles.size(); j++) {
			if (CrateTiles[i]->Get_X_Position() == GoalTiles[j]->Get_X_Position() &&
				CrateTiles[i]->Get_Y_Position() == GoalTiles[j]->Get_Y_Position()) {
				overlap = true;
				break;
			}
		}

		if (overlap) {
			CrateTiles[i]->SetTileID(Constants::CRATE_OBJ_MET_TILE);
			ObjectivesMet++;
		}
		else {
			CrateTiles[i]->SetTileID(Constants::CRATE_TILE);
		}
	}

	PlayerTile->Compute();

	if (Registry::LevelsCompleted[Registry::LevelNumber] == false && ObjectivesMet == GoalTiles.size()) {
		Registry::WinEffectInstance = new WinEffect();
		Registry::LevelsCompleted[Registry::LevelNumber] = true;
	}
}

void LevelManager::Render() {
	for (unsigned int i = 0; i < LevelTiles.size(); i++) {
		LevelTiles[i]->Render();
	}

	for (unsigned int i = 0; i < GoalTiles.size(); i++) {
		GoalTiles[i]->Render();
	}

	for (unsigned int i = 0; i < CrateTiles.size(); i++) {
		CrateTiles[i]->Render();
	}

	PlayerTile->Render();
}

void LevelManager::UndoMove() {
	if (!Registry::LevelsUndone[Registry::LevelNumber]) {
		Registry::LevelsUndone[Registry::LevelNumber] = true;
		Registry::NumberOfMoves[Registry::LevelNumber] = std::clamp(Registry::NumberOfMoves[Registry::LevelNumber] - 1, 0, INT_MAX);

		for (unsigned int i = 0; i < CrateTiles.size(); i++) {
			CrateTiles[i]->Undo();
		}

		PlayerTile->Undo();
	}
}

float LevelManager::TileTest(float* Position, float* Direction) {
	for (unsigned int i = 0; i < LevelTiles.size(); i++) {
		if (Position[0] == LevelTiles[i]->Get_X_Position() &&
			Position[1] == LevelTiles[i]->Get_Y_Position() &&
			LevelTiles[i]->GetTileID() == Constants::WALL_TILE) {
			return Constants::WALL_TILE;
		}
	}

	int CrateChangedIndex = -1;

	for (unsigned int i = 0; i < CrateTiles.size(); i++) {
		if (Position[0] == CrateTiles[i]->Get_X_Position() &&
			Position[1] == CrateTiles[i]->Get_Y_Position()) {
			for (unsigned int j = 0; j < CrateTiles.size(); j++) {
				if (Position[0] + Direction[0] == CrateTiles[j]->Get_X_Position() &&
					Position[1] + Direction[1] == CrateTiles[j]->Get_Y_Position()) {
					return Constants::WALL_TILE;
				}
			}
			float newCenter[2];
			newCenter[0] = CrateTiles[i]->Get_X_Position() + Direction[0];
			newCenter[1] = CrateTiles[i]->Get_Y_Position() + Direction[1];

			for (unsigned int i = 0; i < LevelTiles.size(); i++) {
				if (newCenter[0] == LevelTiles[i]->Get_X_Position() &&
					newCenter[1] == LevelTiles[i]->Get_Y_Position() &&
					LevelTiles[i]->GetTileID() == Constants::WALL_TILE) {
					return Constants::WALL_TILE;
				}
			}

			CrateTiles[i]->SetCenter(newCenter);
			CrateChangedIndex = i;
		}
	}

	for (unsigned int i = 0; i < CrateTiles.size(); i++) {
		if (i == CrateChangedIndex) {
			continue;
		}
		CrateTiles[i]->ResetUndo();
	}

	Registry::LevelsUndone[Registry::LevelNumber] = false;

	return Constants::NULL_TILE;
}