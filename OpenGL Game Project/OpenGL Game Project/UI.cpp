#include "UI.hpp"

#include "Button.hpp"
#include "Text.hpp"
#include "RectangleShape.hpp"
#include "Sprite.hpp"

UI::UI() {
	float ForegroundColor[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
	float Position[2] = { 816, 10 };
	float Padding[2] = { 20, 20 };

	TitleBackground = new RectangleShape();
	TitleBackground->SetColor(Constants::COLOR_TRANS_GRAY);
	TitleBackground->SetCornerRadius(15);
	float TitleBackgroundSize[2] = { 350, 140 };
	float TitleBackgroundCenter[2] = { Registry::DisplaySize[0] / 2.0f, 80 };
	TitleBackground->SetSize(TitleBackgroundSize);
	TitleBackground->SetCenter(TitleBackgroundCenter);

	Title = new Text();
	Title->SetFont("NotoSans-Regular.ttf");
	Title->SetFontSize(70);
	Title->SetText("Sokoban");
	Title->SetForegroundColor(Constants::COLOR_WHITE);
	Title->SetStartPosition(Position);
	Position[1] += 70;

	Position[0] = 875;
	LevelDescriptor = new Text();
	LevelDescriptor->SetFont("NotoSans-Regular.ttf");
	LevelDescriptor->SetFontSize(30);
	LevelDescriptor->SetText("Level: " + std::to_string(static_cast<int>(Registry::LevelNumber)) + " of 3");
	LevelDescriptor->SetForegroundColor(Constants::COLOR_WHITE);
	LevelDescriptor->SetStartPosition(Position);

	Position[0] = 897;
	Position[1] += 30;
	MovesDescriptor = new Text();
	MovesDescriptor->SetFont("NotoSans-Regular.ttf");
	MovesDescriptor->SetFontSize(30);
	MovesDescriptor->SetText("Moves: " + std::to_string(Registry::NumberOfMoves[Registry::LevelNumber]));
	MovesDescriptor->SetForegroundColor(Constants::COLOR_WHITE);
	MovesDescriptor->SetStartPosition(Position);

	float ButtonPosition[2] = { 261, 350 };
	PreviousLevelButton = new Button();
	PreviousLevelButton->SetText("Previous Level");
	PreviousLevelButton->SetCenter(ButtonPosition);

	ButtonPosition[1] += 50.0f;
	NextLevelButton = new Button();
	NextLevelButton->SetText("Next Level");
	NextLevelButton->SetCenter(ButtonPosition);
	Padding[0] = 56;
	NextLevelButton->SetPadding(Padding);

	ButtonPosition[1] += 50.0f * 2;
	ResetButton = new Button();
	ResetButton->SetText("Reset");
	ResetButton->SetCenter(ButtonPosition);
	Padding[0] = 104;
	ResetButton->SetPadding(Padding);

	ButtonPosition[1] += 50.0f;
	UndoButton = new Button();
	UndoButton->SetText("Undo");
	UndoButton->SetCenter(ButtonPosition);
	Padding[0] = 105;
	UndoButton->SetPadding(Padding);

	ButtonPosition[1] += 50.0f * 2;
	CreditsButton = new Button();
	CreditsButton->SetText("Credits");
	CreditsButton->SetCenter(ButtonPosition);
	Padding[0] = 80;
	CreditsButton->SetPadding(Padding);

	ButtonPosition[1] += 50.0f;
	OptionsButton = new Button();
	OptionsButton->SetText("Options");
	OptionsButton->SetCenter(ButtonPosition);
	Padding[0] = 80;
	OptionsButton->SetPadding(Padding);

	ButtonPosition[1] += 50.0f;
	ExitButton = new Button();
	ExitButton->SetText("Exit");
	ExitButton->SetCenter(ButtonPosition);
	Padding[0] = 120;
	ExitButton->SetPadding(Padding);

	HelpBackground = new RectangleShape();
	HelpBackground->SetColor(Constants::COLOR_TRANS_GRAY);
	HelpBackground->SetCornerRadius(15);
	float HelpBackgroundSize[2] = { 490, 300 };
	float HelpBackgroundCenter[2] = { 1660, 540 };
	HelpBackground->SetSize(HelpBackgroundSize);
	HelpBackground->SetCenter(HelpBackgroundCenter);

	HelpText = new Text();
	HelpText->SetFont("NotoSans-Regular.ttf");
	HelpText->SetFontSize(20);
	HelpText->SetText("Sokoban is a classic puzzle game invented in Japan. \
\n\nSokoban means warehouse keeper in Japanese. The objective of the game is \
to push boxes into their correct position in a crowded warehouse with a \
minimal number of moves. The boxes can only be pushed, never pulled, so you \
have to be careful not to push them into a corner where you cant get them out \
again. You can only push one box at a time. \n\nYou can move around by using the \
arrow keys or \nWASD.");
	HelpText->SetForegroundColor(Constants::COLOR_WHITE);
	float InstructionPosition[2] = { 1425, 395 };
	HelpText->SetStartPosition(InstructionPosition);
}

UI::~UI() {
	delete Title, LevelDescriptor, MovesDescriptor;
	delete PreviousLevelButton, NextLevelButton;
	delete ResetButton, UndoButton, OptionsButton;
	delete ExitButton, HelpText, TitleBackground;
	delete HelpBackground, CreditsButton;

	Title = nullptr;
	LevelDescriptor = nullptr;
	MovesDescriptor = nullptr;
	PreviousLevelButton = nullptr;
	NextLevelButton = nullptr;
	ResetButton = nullptr;
	UndoButton = nullptr;
	OptionsButton = nullptr;
	ExitButton = nullptr;
	HelpText = nullptr;
	TitleBackground = nullptr;
	HelpBackground = nullptr;
	CreditsButton = nullptr;
}

void UI::Compute(
	std::function<void()> PreviousLevelButtonCallback,
	std::function<void()> NextLevelButtonCallback,
	std::function<void()> ResetButtonCalback,
	std::function<void()> UndoButtonCallback,
	std::function<void()> OptionsButtonCallback,
	std::function<void()> CreditsButtonCallback,
	std::function<void()> ExitButtonCallback) {
	PreviousLevelButton->Compute(PreviousLevelButtonCallback);
	NextLevelButton->Compute(NextLevelButtonCallback);
	ResetButton->Compute(ResetButtonCalback);
	UndoButton->Compute(UndoButtonCallback);
	OptionsButton->Compute(OptionsButtonCallback);
	CreditsButton->Compute(CreditsButtonCallback);
	ExitButton->Compute(ExitButtonCallback);
}

void UI::Render() {
	TitleBackground->Render();

	Title->Render();

	LevelDescriptor->SetText("Level: " + std::to_string(static_cast<int>(Registry::LevelNumber + 1)) + " of 3");
	LevelDescriptor->Render();

	MovesDescriptor->SetText("Moves: " + std::to_string(Registry::NumberOfMoves[Registry::LevelNumber]));
	if (MovesDescriptor->Render()) {
		float TextSize[2];
		MovesDescriptor->GetRenderedBounds(TextSize);

		float Position[2] = { (Registry::DisplaySize[0] - TextSize[0]) / 2.0f, 110 };
		MovesDescriptor->SetStartPosition(Position);
	}

	PreviousLevelButton->Render();
	NextLevelButton->Render();

	ResetButton->Render();
	UndoButton->Render();

	CreditsButton->Render();
	OptionsButton->Render();
	ExitButton->Render();

	HelpBackground->Render();

	HelpText->Render();
}