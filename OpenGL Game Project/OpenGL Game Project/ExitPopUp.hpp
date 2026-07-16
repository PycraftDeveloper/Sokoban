#pragma once

class RectangleShape;
class Text;
class Button;

class ExitPopUp {
private:
	RectangleShape* Background = nullptr;
	Text* Title = nullptr;
	Button* YesButton = nullptr;
	Button* NoButton = nullptr;

public:
	ExitPopUp();
	~ExitPopUp();

	void Compute();
	void Render();
};