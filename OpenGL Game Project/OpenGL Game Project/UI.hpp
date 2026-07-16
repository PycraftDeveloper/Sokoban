#pragma once

#include <functional>

class Button;
class Text;
class RectangleShape;
class Sprite;

class UI {
private:
	RectangleShape* TitleBackground = nullptr;

	Text* Title = nullptr;
	Text* LevelDescriptor = nullptr;
	Text* MovesDescriptor = nullptr;
	Button* PreviousLevelButton = nullptr;
	Button* NextLevelButton = nullptr;
	Button* ResetButton = nullptr;
	Button* UndoButton = nullptr;
	Button* OptionsButton = nullptr;
	Button* CreditsButton = nullptr;
	Button* ExitButton = nullptr;

	RectangleShape* HelpBackground = nullptr;

	Text* HelpText = nullptr;

	RectangleShape* MusicBackground = nullptr;
	Text* MusicDetailsText = nullptr;
	Sprite* AlbumArt = nullptr;
	RectangleShape* MusicProgressBar = nullptr;
	RectangleShape* MusicProgressMarker = nullptr;

public:
	UI();
	~UI();

	void Compute(
		std::function<void()> PreviousLevelButtonCallback,
		std::function<void()> NextLevelButtonCallback,
		std::function<void()> ResetButtonCalback,
		std::function<void()> UndoButtonCallback,
		std::function<void()> OptionsButtonCallback,
		std::function<void()> CreditsButtonCallback,
		std::function<void()> ExitButtonCallback);

	void Render();
};