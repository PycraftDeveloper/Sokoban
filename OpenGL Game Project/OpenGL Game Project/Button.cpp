#include <functional>

#include "Button.hpp"

#include "Text.hpp"
#include "RectangleShape.hpp"
#include "Mouse.hpp"

Button::Button() {
	Background = new RectangleShape();
	Foreground = new RectangleShape();
	Content = new Text();

	Background->SetCornerRadius(15);
	Foreground->SetCornerRadius(15);
	Foreground->SetWidth(3);

	Background->SetColor(Constants::COLOR_TRANS_GRAY);

	Content->SetFont(FontPath);
	Content->SetFontSize(FontSize);
	Content->SetForegroundColor(Constants::COLOR_WHITE);
	float StartPosition[2] = { 99999, 99999 };
	Content->SetStartPosition(StartPosition);
}

Button::~Button() {
	delete Background, Foreground, Content;
}

void Button::SetFontPath(std::string newFontPath) {
	if (newFontPath == FontPath) {
		return;
	}

	FontPath = newFontPath;
	Content->SetFont(FontPath);
}

void Button::SetFontSize(unsigned int newFontSize) {
	if (newFontSize == FontSize) {
		return;
	}

	FontSize = newFontSize;
	Content->SetFontSize(FontSize);
}

void Button::SetText(std::string ButtonTextContent) {
	Content->SetText(ButtonTextContent);
}

void Button::SetCenter(float* newCenter) {
	if (newCenter[0] == Center[0] && newCenter[1] == Center[1]) {
		return;
	}

	Center[0] = newCenter[0];
	Center[1] = newCenter[1];

	Foreground->SetCenter(Center);
	Background->SetCenter(Center);
}

void Button::Compute(std::function<void()> ClickCallback) {
	float Anchor[2] = { TextAnchor[0] - Padding[0] * 0.5f, TextAnchor[1] - Padding[1] * 0.5f };
	if (Registry::MouseInstance->GetIsHovering(Anchor, Size)) {
		if (!PreviouslyHovering) {
			State = Constants::BUTTON_HOVERED;
			StateChanged = true;
		}

		if (Registry::MouseInstance->GetIsClicked()) {
			ClickCallback();
		}
		PreviouslyHovering = true;
	}
	else {
		if (PreviouslyHovering) {
			State = Constants::BUTTON_IDLE;
			StateChanged = true;
			PreviouslyHovering = false;
		}
	}
}

bool Button::Render() {
	bool outSizeChanged = false;

	if (StateChanged) {
		StateChanged = false;

		if (State == Constants::BUTTON_IDLE) {
			Foreground->SetColor(Constants::COLOR_WHITE);
		}
		else {
			Foreground->SetColor(Constants::COLOR_BLACK);
		}
	}

	if (SizeChanged) {
		SizeChanged = false;

		Content->GetRenderedBounds(Size);
		Size[0] += Padding[0];
		Size[1] += Padding[1];

		Background->SetSize(Size);
		Foreground->SetSize(Size);

		float contentSize[2];
		Content->GetRenderedBounds(contentSize);

		TextAnchor[0] = Center[0] - Size[0] * 0.5f + Padding[0] * 0.5f;
		TextAnchor[1] = Center[1] - Size[1] * 0.5f + Padding[1] * 0.5f;
		TextAnchor[1] -= 3.0f;
		Content->SetStartPosition(TextAnchor);

		outSizeChanged = true;
	}

	Background->Render();
	Foreground->Render();
	if (Content->Render()) {
		SizeChanged = true;
	}

	return outSizeChanged;
}