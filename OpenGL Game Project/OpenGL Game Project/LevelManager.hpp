#pragma once

#include <vector>

class Sprite;
class PlayerSprite;

class LevelManager {
private:
	std::vector<Sprite*> LevelTiles;
	std::vector<Sprite*> GoalTiles;
	std::vector<Sprite*> CrateTiles;
	PlayerSprite* PlayerTile;

	int MapTileSize;

	char CurrentLevelID;

	bool LevelOpen = false;

public:
	~LevelManager();

	void SaveLevel(char LevelID);

	void LoadLevel(char LevelID, bool Reset = false);

	void Compute();

	void Render();

	void UndoMove();

	float TileTest(float* Position, float* Direction);
};