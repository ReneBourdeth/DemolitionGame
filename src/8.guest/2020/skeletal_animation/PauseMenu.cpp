// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "PauseMenu.h"
#include "Game.h"
#include "DialogBox.h"
#include <SDL/SDL.h>

PauseMenu::PauseMenu(Game* game)
	:UIScreen(game)
{
	if(mGame->GetState() == Game::EGameplay)
		mGame->SetState(Game::EPaused);
	SetRelativeMouseMode(false);
	SetTitle("Paused");
	AddButton("ResumeButton", [this]() {
		Close();
	});
	AddButton("QuitButton", [this]() {  //Carsen changed this. UseTextDirect is better (Thanks Mya)
		new DialogBox(mGame, "Quit?",
			[this]() {
				mGame->SetState(Game::EQuit);
		});
	});
}

PauseMenu::~PauseMenu()
{
	SetRelativeMouseMode(true);
	if (!(mGame->GetPlayerCar()->GetHP() <= 0))
		mGame->SetState(Game::EGameplay);
	else
		mGame->SetState(Game::EGameOver);
}

void PauseMenu::HandleKeyPress(int key)
{
	UIScreen::HandleKeyPress(key);
	
	if (key == SDLK_ESCAPE)
	{
		Close();
	}
}
