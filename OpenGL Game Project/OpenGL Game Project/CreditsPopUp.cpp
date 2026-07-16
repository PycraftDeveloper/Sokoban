#include "CreditsPopUp.hpp"
#include "RectangleShape.hpp"
#include "Text.hpp"
#include "Button.hpp"
#include "Constants.hpp"
#include "Registry.hpp"
#include "Display.hpp"

CreditsPopUp::CreditsPopUp() {
	Background = new RectangleShape();
	float Size[2] = { 800, 400 }; // -125
	float Center[2] = {
		Registry::DisplaySize[0] / 2.0f,
		Registry::DisplaySize[1] / 2.0f };

	Background->SetSize(Size);
	Background->SetColor(Constants::COLOR_TRANS_GRAY);
	Background->SetCenter(Center);
	Background->SetCornerRadius(20);

	float TextPosition[2] = { 905, 345 };
	Title = new Text();
	Title->SetFont("NotoSans-Regular.ttf");
	Title->SetFontSize(30);
	Title->SetText("Credits");
	Title->SetForegroundColor(Constants::COLOR_WHITE);
	Title->SetStartPosition(TextPosition);

	float CreditsBodyPosition[2] = { 680 - 100, 385 };
	CreditsBody = new Text();
	CreditsBody->SetFont("NotoSans-Regular.ttf");
	CreditsBody->SetFontSize(20);
	CreditsBody->SetText("Sokoban (ILA) was made using: \
\n > Visual Studio, Visual Studio Code & GIMP. \
\n\nThird party assets: \
\n > Crate Texture - ModernGL \
\n          https://github.com/moderngl/moderngl \
\n          (MIT, see 'ModernGL - LICENSE.txt') \
\n\
\n > Background \
- Alive by Krisu \
\n          https ://youtu.be/7DTyjTubQXs \
	\n\
	\n > Font - Noto Sans \
	\n          https://fonts.google.com/noto/specimen/Noto+Sans?query=Noto+Sans \
	\n          (OFL, see 'NotoSans - LICENSE.txt')");

	CreditsBody->SetForegroundColor(Constants::COLOR_WHITE);
	CreditsBody->SetStartPosition(CreditsBodyPosition);

	float CloseButtonPosition[2] = { 960, 705 };
	float CloseButtonPadding[2] = { 105, 20 };
	CloseButton = new Button();
	CloseButton->SetText("Close");
	CloseButton->SetCenter(CloseButtonPosition);
	CloseButton->SetPadding(CloseButtonPadding);
}

CreditsPopUp::~CreditsPopUp() {
	delete Background;
	delete Title;
	delete CreditsBody;
	delete CloseButton;
	Background = nullptr;
	Title = nullptr;
	CreditsBody = nullptr;
	CloseButton = nullptr;
}

void CloseButtonCallback() {
	delete Registry::CreditsPopUpInstance;
	Registry::CreditsPopUpInstance = nullptr;
}

void CreditsPopUp::Compute() {
	CloseButton->Compute(CloseButtonCallback);
}

void CreditsPopUp::Render() {
	Background->Render();
	Title->Render();

	CreditsBody->Render();

	CloseButton->Render();
}