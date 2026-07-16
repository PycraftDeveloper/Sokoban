#include <iostream>
#include <algorithm>
#include <cstdio>

#include "OptionsPopUp.hpp"
#include "RectangleShape.hpp"
#include "Text.hpp"
#include "Button.hpp"
#include "Constants.hpp"
#include "Registry.hpp"
#include "Display.hpp"
#include "Mouse.hpp"
#include "LevelManager.hpp"

OptionsPopUp::OptionsPopUp() {
	Background = new RectangleShape();
	float Size[2] = { 600, 250 };
	float Center[2] = {
		Registry::DisplaySize[0] / 2.0f,
		Registry::DisplaySize[1] / 2.0f + 35 };

	Background->SetSize(Size);
	Background->SetColor(Constants::COLOR_TRANS_GRAY);
	Background->SetCenter(Center);
	Background->SetCornerRadius(20);

	float TextPosition[2] = { 900, 470 };
	Title = new Text();
	Title->SetFont("NotoSans-Regular.ttf");
	Title->SetFontSize(30);
	Title->SetText("Options");
	Title->SetForegroundColor(Constants::COLOR_WHITE);
	Title->SetStartPosition(TextPosition);

	float ButtonPosition[2] = { 960, 600 };
	float Padding[2] = { 20, 20 };
	ResetButton = new Button();
	ResetButton->SetText("Reset");
	ResetButton->SetCenter(ButtonPosition);
	Padding[0] = 104;
	ResetButton->SetPadding(Padding);

	ButtonPosition[1] += 50;
	Padding[0] = 110;
	BackButton = new Button();
	BackButton->SetText("Back");
	BackButton->SetCenter(ButtonPosition);
	BackButton->SetPadding(Padding);
}

OptionsPopUp::~OptionsPopUp() {
	delete Background, Title, AdjustHint;
	delete ResetButton, BackButton;
	Background = nullptr;
	Title = nullptr;
	AdjustHint = nullptr;
	ResetButton = nullptr;
	BackButton = nullptr;
}

void ResetButtonCallback() {
	for (unsigned int i = 0; i < 3; i++) {
		Registry::NumberOfMoves[i] = 0;
		Registry::LevelsCompleted[i] = false;
		Registry::LevelsUndone[i] = false;
	}

	std::remove("saved/LevelOne/objects.txt");
	std::remove("saved/LevelTwo/objects.txt");
	std::remove("saved/LevelThree/objects.txt");

	Registry::LevelManagerInstance->LoadLevel(Registry::LevelNumber, true);
}

void BackButtonCallback() {
	delete Registry::OptionsPopUpInstance;
	Registry::OptionsPopUpInstance = nullptr;
}

void OptionsPopUp::Compute() {
	ResetButton->Compute(ResetButtonCallback);
	BackButton->Compute(BackButtonCallback); // MUST be last!!!
}

void OptionsPopUp::Render() {
	Background->Render();
	Title->Render();

	if (AdjustPromptNeeded && AdjustHint->Render()) {
		float TextSize[2];
		AdjustHint->GetRenderedBounds(TextSize);

		float Position[2] = { (Registry::DisplaySize[0] - TextSize[0]) / 2.0f, 530 };
		AdjustHint->SetStartPosition(Position);
	}

	ResetButton->Render();
	BackButton->Render();
}