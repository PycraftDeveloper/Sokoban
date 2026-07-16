#include "PlayerSprite.hpp"
#include "Keyboard.hpp"
#include "Registry.hpp"
#include "LevelManager.hpp"
#include "ExitPopUp.hpp"
#include "OptionsPopUp.hpp"

void PlayerSprite::Compute() {
	float newCenter[2];
	newCenter[0] = Center[0];
	newCenter[1] = Center[1];

	if (Registry::KeyboardInstance->GetUpKeyPressed()) {
		newCenter[1] -= Size * 2;

		float Direction[2] = { 0, -Size * 2 };
		if (Registry::LevelManagerInstance->TileTest(newCenter, Direction) == Constants::WALL_TILE) {
			newCenter[1] += Size * 2;
		}

		delete Registry::ExitPopUpInstance;
		Registry::ExitPopUpInstance = nullptr;

		delete Registry::OptionsPopUpInstance;
		Registry::OptionsPopUpInstance = nullptr;
	}

	if (Registry::KeyboardInstance->GetDownKeyPressed()) {
		newCenter[1] += Size * 2;
		float Direction[2] = { 0, Size * 2 };
		if (Registry::LevelManagerInstance->TileTest(newCenter, Direction) == Constants::WALL_TILE) {
			newCenter[1] -= Size * 2;
		}

		delete Registry::ExitPopUpInstance;
		Registry::ExitPopUpInstance = nullptr;

		delete Registry::OptionsPopUpInstance;
		Registry::OptionsPopUpInstance = nullptr;
	}

	if (Registry::KeyboardInstance->GetLeftKeyPressed()) {
		newCenter[0] -= Size * 2;
		float Direction[2] = { -Size * 2, 0 };
		if (Registry::LevelManagerInstance->TileTest(newCenter, Direction) == Constants::WALL_TILE) {
			newCenter[0] += Size * 2;
		}

		delete Registry::ExitPopUpInstance;
		Registry::ExitPopUpInstance = nullptr;

		delete Registry::OptionsPopUpInstance;
		Registry::OptionsPopUpInstance = nullptr;
	}

	if (Registry::KeyboardInstance->GetRightKeyPressed()) {
		newCenter[0] += Size * 2;
		float Direction[2] = { Size * 2, 0 };
		if (Registry::LevelManagerInstance->TileTest(newCenter, Direction) == Constants::WALL_TILE) {
			newCenter[0] -= Size * 2;
		}

		delete Registry::ExitPopUpInstance;
		Registry::ExitPopUpInstance = nullptr;

		delete Registry::OptionsPopUpInstance;
		Registry::OptionsPopUpInstance = nullptr;
	}

	if (SetCenter(newCenter)) {
		Registry::NumberOfMoves[Registry::LevelNumber]++;
	}
}