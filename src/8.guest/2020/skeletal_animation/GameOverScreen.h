//Implemented by Anand & Carsen

#pragma once
#include "UIScreen.h"
#include "Game.h"

class GameOverScreen : public UIScreen
{
public:
    GameOverScreen(Game* game, bool isWin);
    ~GameOverScreen();

    void HandleKeyPress(int key) override;
};