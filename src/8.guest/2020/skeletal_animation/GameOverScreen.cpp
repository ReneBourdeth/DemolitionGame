//Implemented by Anand & Carsen

#include "GameOverScreen.h"
#include "Texture.h"
#include "Font.h"
#include "Math.h"
#include "DialogBox.h"

GameOverScreen::GameOverScreen(Game* game, bool isWin) : UIScreen(game)
{
    std::string titleText = isWin ? "You Win!" : "You Lose!"; //Carsen changed this. UseTextDirect is better (Thanks Mya)
    Vector3 color = Vector3(1.0f, 1.0f, 1.0f);
    int pointSize = 48;
    SetTitle(titleText, color, pointSize);

	SetRelativeMouseMode(false);
	AddButton("QuitButton", [this]() { //Carsen
		new DialogBox(mGame, "Quit",
			[this]() {
				mGame->SetState(Game::EQuit);
			});
		});
}

GameOverScreen::~GameOverScreen()
{

}

void GameOverScreen::HandleKeyPress(int key)
{
	UIScreen::HandleKeyPress(key);
}