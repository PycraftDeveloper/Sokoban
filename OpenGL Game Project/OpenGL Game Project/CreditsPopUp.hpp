#pragma once

class RectangleShape;
class Text;
class Button;

class CreditsPopUp {
private:
	RectangleShape* Background = nullptr;
	Text* Title = nullptr;
	Button* CloseButton = nullptr;
	Text* CreditsBody = nullptr;

public:
	CreditsPopUp();
	~CreditsPopUp();

	void Compute();
	void Render();
};