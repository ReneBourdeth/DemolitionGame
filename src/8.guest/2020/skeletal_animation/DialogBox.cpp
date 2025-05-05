// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "DialogBox.h"
#include "Game.h"
#include "Renderer.h"
#include <SDL/SDL.h>

DialogBox::DialogBox(Game* game, const std::string& text,
	std::function<void()> onOK)
	:UIScreen(game)
{
	// Adjust positions for dialog box
	mBGPos = Vector2(0.0f, 110.0f); //Mya modified this to accomodate the new asset (drawn by me)
	mTitlePos = Vector2(0.0f, 146.0f); //Mya ^^
	mNextButtonPos = Vector2(0.0f, 0.0f);

	mBackground = mGame->GetRenderer()->GetTexture("Assets/DialogBG.png");
	SetTitle(text, Vector3(1.0f, 1.0f, 1.0f), 36); //Mya changed the color to white
	AddButton("OKButton", [onOK]() {
		onOK();
	});
	AddButton("CancelButton", [this]() { 
		Close();
	});
}

DialogBox::~DialogBox()
{
}
