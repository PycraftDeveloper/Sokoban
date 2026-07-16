#include "ExitPopUp.hpp"
#include "RectangleShape.hpp"
#include "Text.hpp"
#include "Button.hpp"
#include "Constants.hpp"
#include "Registry.hpp"
#include "Display.hpp"

ExitPopUp::ExitPopUp() {
	Background = new RectangleShape();
	float Size[2] = { 600, 150 };
	float Center[2] = {
		Registry::DisplaySize[0] / 2.0f,
		Registry::DisplaySize[1] / 2.0f };

	Background->SetSize(Size);
	Background->SetColor(Constants::COLOR_TRANS_GRAY);
	Background->SetCenter(Center);
	Background->SetCornerRadius(20);

	float TextPosition[2] = { 760, 470 };
	Title = new Text();
	Title->SetFont("NotoSans-Regular.ttf");
	Title->SetFontSize(30);
	Title->SetText("Are you sure you want to exit?");
	Title->SetForegroundColor(Constants::COLOR_WHITE);
	Title->SetStartPosition(TextPosition);

	float YesButtonPosition[2] = { 840, 580 };
	float YesButtonPadding[2] = { 100, 20 };
	YesButton = new Button();
	YesButton->SetText("Yes");
	YesButton->SetCenter(YesButtonPosition);
	YesButton->SetPadding(YesButtonPadding);

	float NoButtonPosition[2] = { 1080, 580 };
	float NoButtonPadding[2] = { 105, 20 };
	NoButton = new Button();
	NoButton->SetText("No");
	NoButton->SetCenter(NoButtonPosition);
	NoButton->SetPadding(NoButtonPadding);
}

ExitPopUp::~ExitPopUp() {
	delete Background;
	delete Title;
	delete YesButton;
	delete NoButton;
	Background = nullptr;
	Title = nullptr;
	YesButton = nullptr;
	NoButton = nullptr;
}

void YesButtonCallback() {
	glfwSetWindowShouldClose(Registry::DisplayInstance->window, GLFW_TRUE);
}

void NoButtonCallback() {
	delete Registry::ExitPopUpInstance;
	Registry::ExitPopUpInstance = nullptr;
}

void ExitPopUp::Compute() {
	YesButton->Compute(YesButtonCallback);
	NoButton->Compute(NoButtonCallback);
}

void ExitPopUp::Render() {
	Background->Render();
	Title->Render();
	YesButton->Render();
	NoButton->Render();
}