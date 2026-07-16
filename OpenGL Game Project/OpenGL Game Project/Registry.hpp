#pragma once

#include <map>
#include <string>

// Only build once!
#ifndef REGISTRY_H
#define REGISTRY_H

// Forward define to avoid circ includes and bloat
class Display;
class FontAtlas;
class Texture;
class Mouse;
class LevelManager;
class Keyboard;
class WinEffect;
class Shader;
class ExitPopUp;
class OptionsPopUp;
class CreditsPopUp;

namespace Registry {
	extern Display* DisplayInstance;
	extern std::map<std::pair<std::string, unsigned int>, FontAtlas*> FontAtlases;
	extern Texture* TextureTiles;
	extern Mouse* MouseInstance;
	extern char LevelNumber;
	extern LevelManager* LevelManagerInstance;
	extern int NumberOfMoves[3];
	extern bool LevelsCompleted[3];
	extern bool LevelsUndone[3];
	extern Keyboard* KeyboardInstance;
	extern float DeltaTime;
	extern WinEffect* WinEffectInstance;
	extern unsigned int DisplaySize[2];
	extern ExitPopUp* ExitPopUpInstance;

	extern OptionsPopUp* OptionsPopUpInstance;
	extern CreditsPopUp* CreditsPopUpInstance;

	// These shaders are used every frame
	extern Shader* GenericShaderInstance;
	extern Shader* TextShaderInstance;
	extern Shader* TilemapShaderInstance;
	extern Shader* ParticleShaderInstance;
}

#endif