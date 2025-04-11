// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

//modified by Mya & Sameen

#include "HUD.h"
#include "Texture.h"
#include "Shader.h"
#include "Game.h"
#include "Renderer.h"
#include "PhysWorld.h"
#include <algorithm>
#include "TargetComponent.h"
#include "Font.h"
#include "CarActor.h"

HUD::HUD(Game* game)
    : UIScreen(game),
    mCurrentSpeed(0.0f),
    mSpeedText("0 mph"),
    mSpeedTextPos(-260.0f, -310.0f) //Mya: position above health bar
{
    Renderer* r = mGame->GetRenderer();

    mFont = game->GetFont("Assets/slkscr.ttf"); //Mya: font retrieved from: https://www.fontsquirrel.com/fonts/list/classification/pixel
    mHealthBar = r->GetTexture("Assets/5HealthBar.png"); //Mya: Health bar drawn by me

    if (!mFont)
    {
        SDL_Log("Failed to load font for HUD.");
    }
}

HUD::~HUD()
{

}

void HUD::Update(float deltaTime)
{
    UIScreen::Update(deltaTime);
    UpdateSpeedometer(deltaTime);
    UpdateHealthBar(deltaTime);
}

void HUD::UpdateSpeedometer(float deltaTime)
{
    //Mya: based on data from CarActor.cpp 
    if (mCar)
    {
        //get raw speed from CarActor (-2500 to 3000)
        float rawSpeed = mCar->GetCurrentSpeed(); //Just merged, leaving a comment to push -- Carsen Mendoza

        //scale to reasonable display speed (0-100)
        float displaySpeed = fabsf(rawSpeed) * (100.0f / 3000.0f);

        //clamp to 0-100 range
        displaySpeed = Math::Clamp(displaySpeed, 0.0f, 100.0f);

        if (rawSpeed < -1.0f) 
        {//display (R) if moving backwards
            mSpeedText = std::to_string((int)displaySpeed) + " mph (R)";
        }

        else 
        {
            mSpeedText = std::to_string((int)displaySpeed) + " mph";
        }
    }

    else 
    {
        mSpeedText = "0 mph";
    }
}


//sameen
void HUD::UpdateHealthBar(float deltaTime)
{
    if (mCar)
    {
        int hp = mCar->GetHP();
        Renderer* r = mGame->GetRenderer();

        const char* healthTexturePath;
        if (hp <= 0) {
            healthTexturePath = "Assets/0HealthBar.png";
            mHealthState = 0;
        }
        else if (hp <= 100) {
            healthTexturePath = "Assets/1HealthBar.png";
            mHealthState = 1;
        }
        else if (hp <= 200) {
            healthTexturePath = "Assets/2HealthBar.png";
            mHealthState = 2;
        }
        else if (hp <= 300) {
            healthTexturePath = "Assets/3HealthBar.png";
            mHealthState = 3;
        }
        else if (hp <= 400) {
            healthTexturePath = "Assets/4HealthBar.png";
            mHealthState = 4;
        }
        else {
            healthTexturePath = "Assets/5HealthBar.png";
            mHealthState = 5;
        }

        //Mya: load the appropriate texture if it's not already loaded
        if (mCurrentHealthTexturePath != healthTexturePath)
        {
            mHealthBar = r->GetTexture(healthTexturePath);
            mCurrentHealthTexturePath = healthTexturePath;
        }
    }
}

void HUD::Draw(Shader* shader)
{
    //Mya: draw the health bar with the appropriate texture
    if (mHealthBar)
    {
        Vector2 healthBarPos(-300.0f, -350.0f);

        DrawTexture(shader, mHealthBar, healthBarPos);
    }

    if (mFont)
    {
        //Mya: use new direct rending method from font.cpp
        Texture* speedTexture = mFont->RenderTextDirect(mSpeedText, Vector3(1.0f, 1.0f, 1.0f), 42);

        if (speedTexture)
        {
            DrawTexture(shader, speedTexture, mSpeedTextPos, 1.0f);
            speedTexture->Unload();
            delete speedTexture;
        }
    }

    //if (mFont)
    //{
    //    //render the speed text (white color, 32-point size)
    //    Texture* speedTexture = mFont->RenderText(mSpeedText, Vector3(1.0f, 1.0f, 1.0f), 32);
    //    if (speedTexture)
    //    {
    //        //draw the texture
    //        DrawTexture(shader, speedTexture, mSpeedTextPos, 1.0f);

    //        //clean up the texture after rendering
    //        speedTexture->Unload();
    //        delete speedTexture;
    //    }
    //}
}













//HUD::HUD(Game* game)
//    : UIScreen(game),
//    mCurrentSpeed(0.0f),
//    mSpeedText("0 mph"),
//    mSpeedTextPos(-260.0f, -310.0f) //Mya: position above health bar
//{
//    Renderer* r = mGame->GetRenderer();

//HUD::HUD(Game* game)
//	:UIScreen(game)
//	,mRadarRange(2000.0f)
//	,mRadarRadius(92.0f)
//	,mTargetEnemy(false)
//{
//	Renderer* r = mGame->GetRenderer();
//	mHealthBar = r->GetTexture("Assets/5HealthBar.png");
//	mRadar = r->GetTexture("Assets/Radar.png");
//	mCrosshair = r->GetTexture("Assets/Crosshair.png");
//	mCrosshairEnemy = r->GetTexture("Assets/CrosshairRed.png");
//	mBlipTex = r->GetTexture("Assets/Blip.png");
//	mRadarArrow = r->GetTexture("Assets/RadarArrow.png");
//}
//
//
////HUD::HUD(Game* game, CarActor* player) //sameen
////		:UIScreen(game)
////	,mRadarRange(2000.0f)
////	,mRadarRadius(92.0f)
////	,mTargetEnemy(false)
////{
////	Renderer* r = mGame->GetRenderer();
////	mHealthBar = r->GetTexture("Assets/5HealthBar.png");
////	mRadar = r->GetTexture("Assets/Radar.png");
////	mCrosshair = r->GetTexture("Assets/Crosshair.png");
////	mCrosshairEnemy = r->GetTexture("Assets/CrosshairRed.png");
////	mBlipTex = r->GetTexture("Assets/Blip.png");
////	mRadarArrow = r->GetTexture("Assets/RadarArrow.png");
////}
//HUD::~HUD()
//{
//
//}
//
//
//
//void HUD::Update(float deltaTime)
//{
//	UIScreen::Update(deltaTime);
//	UpdateCrosshair(deltaTime);
//	UpdateRadar(deltaTime);
//	UpdateHealthBar(deltaTime); // Call the function to update HP bar //sameen
//}
//
//
//void HUD::Draw(Shader* shader)//SAMEEN
//{
//	// Draw the health bar first
//	if (mHealthBar)
//	{
//		const Vector2 cHealthBarPos(-350.0f, -250.0f); // Adjusted position
//		SDL_Log("Drawing Health Bar at position: (%f, %f)", cHealthBarPos.x, cHealthBarPos.y);
//		DrawTexture(shader, mHealthBar, cHealthBarPos, 1.0f); // Render the texture
//	}
//	else
//	{
//		SDL_Log("mHealthBar texture is nullptr!");
//	}
//
//	// Now, draw other UI elements (radar, crosshair, etc.)
//	const Vector2 cRadarPos(-390.0f, 275.0f);
//	DrawTexture(shader, mRadar, cRadarPos, 1.0f);
//}
//
//
//
//void HUD::AddTargetComponent(TargetComponent* tc)
//{
//	mTargetComps.emplace_back(tc);
//}
//
//void HUD::RemoveTargetComponent(TargetComponent* tc)
//{
//	auto iter = std::find(mTargetComps.begin(), mTargetComps.end(),
//		tc);
//	mTargetComps.erase(iter);
//}
//void HUD::UpdateHealthBar(float deltaTime) //sameen 
//{
//	int hp = mPlayer->GetHP(); // Access the player's HP directly
//	Renderer* r = mGame->GetRenderer();
//
//	// Debugging: Log HP value
//	SDL_Log("Player HP: %d", hp);
//
//	// Select health bar texture based on HP range
//	if (hp > 400)
//	{
//		mHealthBar = r->GetTexture("Assets/5HealthBar.png");
//	}
//	else if (hp > 300)
//	{
//		mHealthBar = r->GetTexture("Assets/4HealthBar.png");
//	}
//	else if (hp > 200)
//	{
//		mHealthBar = r->GetTexture("Assets/3HealthBar.png");
//	}
//	else if (hp > 100)
//	{
//		mHealthBar = r->GetTexture("Assets/2HealthBar.png");
//	}
//	else  (hp > 0);
//	{
//		mHealthBar = r->GetTexture("Assets/1HealthBar.png");
//	}
//
//	// Debugging: Log the texture loading status
//	if (mHealthBar == nullptr)
//	{
//		SDL_Log("Failed to load health bar texture!");
//	}
//	else
//	{
//		SDL_Log("Health bar texture updated.");
//	}
//}
//
//
//
//void HUD::UpdateCrosshair(float deltaTime)
//{
//	// Reset to regular cursor
//	mTargetEnemy = false;
//	// Make a line segment
//	const float cAimDist = 5000.0f;
//	Vector3 start, dir;
//	mGame->GetRenderer()->GetScreenDirection(start, dir);
//	LineSegment l(start, start + dir * cAimDist);
//	// Segment cast
//	PhysWorld::CollisionInfo info;
//	if (mGame->GetPhysWorld()->SegmentCast(l, info))
//	{
//		// Is this a target?
//		for (auto tc : mTargetComps)
//		{
//			if (tc->GetOwner() == info.mActor)
//			{
//				mTargetEnemy = true;
//				break;
//			}
//		}
//	}
//}
//
//void HUD::UpdateRadar(float deltaTime)
//{
//	//return;
//
//	//// Clear blip positions from last frame
//	//mBlips.clear();
//	//
//	//// Convert player position to radar coordinates (x forward, z up)
//	//Vector3 playerPos = mGame->GetPlayer()->GetPosition();
//	//Vector2 playerPos2D(playerPos.y, playerPos.x);
//	//// Ditto for player forward
//	//Vector3 playerForward = mGame->GetPlayer()->GetForward();
//	//Vector2 playerForward2D(playerForward.x, playerForward.y);
//	//
//	//// Use atan2 to get rotation of radar
//	//float angle = Math::Atan2(playerForward2D.y, playerForward2D.x);
//	//// Make a 2D rotation matrix
//	//Matrix3 rotMat = Matrix3::CreateRotation(angle);
//	//
//	//// Get positions of blips
//	//for (auto tc : mTargetComps)
//	//{
//	//	Vector3 targetPos = tc->GetOwner()->GetPosition();
//	//	Vector2 actorPos2D(targetPos.y, targetPos.x);
//	//	
//	//	// Calculate vector between player and target
//	//	Vector2 playerToTarget = actorPos2D - playerPos2D;
//	//	
//	//	// See if within range
//	//	if (playerToTarget.LengthSq() <= (mRadarRange * mRadarRange))
//	//	{
//	//		// Convert playerToTarget into an offset from
//	//		// the center of the on-screen radar
//	//		Vector2 blipPos = playerToTarget;
//	//		blipPos *= mRadarRadius/mRadarRange;
//	//		
//	//		// Rotate blipPos
//	//		blipPos = Vector2::Transform(blipPos, rotMat);
//	//		mBlips.emplace_back(blipPos);
//	//	}
//	//}
//}
//void HUD::SetVisible(bool visible)
//{
//	mMeshComp->SetVisible(visible);
//}