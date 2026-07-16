#pragma once

#include <functional>

#include "Constants.hpp"

class RectangleShape;
class Text;

class Button {
private:
	RectangleShape* Background;
	RectangleShape* Foreground;
	Text* Content;

	float Padding[2] = { 20, 20 };
	float Size[2];

	std::string FontPath = "NotoSans-Regular.ttf";
	unsigned int FontSize = 20;

	float Center[2];
	float TextAnchor[2];

	char State = Constants::BUTTON_IDLE;
	bool StateChanged = true;

	bool PreviouslyHovering = false;
	bool SizeChanged = true;

public:
	Button();

	~Button();

	void SetCenter(float* newCenter);

	void SetFontSize(unsigned int newFontSize);

	void SetFontPath(std::string newFontPath);

	void SetText(std::string ButtonTextContent);

	void Compute(std::function<void()> ClickCallback);

	bool Render();

	void SetPadding(float* newPadding) {
		if (newPadding[0] == Padding[0] && newPadding[1] == Padding[1]) {
			return;
		}

		SizeChanged = true;
		Padding[0] = newPadding[0];
		Padding[1] = newPadding[1];
	}

	void GetSize(unsigned int* OutSize) {
		OutSize[0] = Size[0];
		OutSize[1] = Size[1];
	}
};