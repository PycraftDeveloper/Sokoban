#include <map>

#include "Registry.hpp"

namespace Registry {
	Display* DisplayInstance = nullptr;
	std::map<std::pair<std::string, unsigned int>, FontAtlas*> FontAtlases;
	Texture* TextureTiles;
	Mouse* MouseInstance = nullptr;
	char LevelNumber = 0;
	LevelManager* LevelManagerInstance = nullptr;
	int NumberOfMoves[3] = { 0 };
	bool LevelsCompleted[3] = { false };
	bool LevelsUndone[3] = { false };
	Keyboard* KeyboardInstance = nullptr;
	float DeltaTime = 0;
	unsigned int DisplaySize[2];
	float
		Volume = 0.1f;
	OptionsPopUp* OptionsPopUpInstance = nullptr;
	float MusicProgress = 0.0f;
	CreditsPopUp* CreditsPopUpInstance = nullptr;

	ExitPopUp* ExitPopUpInstance = nullptr;
	WinEffect* WinEffectInstance = nullptr;
	Shader* GenericShaderInstance = nullptr;
	Shader* TextShaderInstance = nullptr;
	Shader* TilemapShaderInstance = nullptr;
	Shader* ParticleShaderInstance = nullptr;
}