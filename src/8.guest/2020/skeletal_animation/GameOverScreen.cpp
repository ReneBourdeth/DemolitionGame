//Implemented by Anand

#include "GameOverScreen.h"
#include "Texture.h"
#include "Font.h"
#include "Math.h"

GameOverScreen::GameOverScreen(Game* game, bool isWin) : UIScreen(game)
{
    std::string titleText = isWin ? "You Win!" : "You Lose!";
    Vector3 color = Vector3(1.0f, 1.0f, 1.0f);
    int pointSize = 48;
    SetTitle(titleText, color, pointSize);
}

GameOverScreen::~GameOverScreen()
{

}