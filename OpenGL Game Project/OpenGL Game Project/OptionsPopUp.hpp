#pragma once

class RectangleShape;
class Text;
class Button;

class OptionsPopUp {
private:
	RectangleShape* Background = nullptr;
	Text* Title = nullptr;
	Text*
		Volume = nullptr;
	Text* AdjustHint = nullptr;
	Button* ResetButton = nullptr;
	Button* BackButton = nullptr;

	bool AdjustPromptNeeded = false;

public:
	OptionsPopUp();
	~OptionsPopUp();

	void Compute();
	void Render();
};