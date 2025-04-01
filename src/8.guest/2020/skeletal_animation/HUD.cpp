// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

//modified by Mya
//comment

#include "HUD.h"
#include "Texture.h"
#include "Shader.h"
#include "Game.h"
#include "Renderer.h"
#include "PhysWorld.h"
#include <algorithm>
#include "TargetComponent.h"
#include "Font.h"
//
//HUD::HUD(Game* game)
//    : UIScreen(game),
//    mCurrentSpeed(0.0f),
//    mSpeedText("0 mph"),
//    mSpeedTextPos(-400.0f, -350.0f) //position in bottom left
//{
//    mFont = game->GetFont("Assets/Carlito-Regular.ttf");
//
//    if (!mFont)
//    {
//        SDL_Log("Failed to load font for HUD.");
//    }
//}
//
//
//
//HUD::~HUD()
//{
//
//}
//
//void HUD::Update(float deltaTime)
//{
//    UIScreen::Update(deltaTime);
//    UpdateSpeedometer(deltaTime);
//    UpdateHealthBar(deltaTime);//sameenr
//}
//
//void HUD::UpdateSpeedometer(float deltaTime)
//{
//    //Mya: Placeholder data for testing, will be removed once player car is implemented
//    static float time = 0.0f;
//    time += deltaTime;
//
//    mCurrentSpeed = 60.0f + 60.0f * sinf(time * 0.5f);
//
//    //Mya: convert to int for display
//    mSpeedText = std::to_string(static_cast<int>(mCurrentSpeed)) + " mph";
//}
//
////sameen
//void HUD::UpdateHealthBar(float deltaTime)
//{
//
//}
//
////sameen
//void HUD::Draw(Shader* shader)
//{
//    if (mFont)
//    {
//        //Mya: use new direct rending method from font.cpp
//        Texture* speedTexture = mFont->RenderTextDirect(mSpeedText, Vector3(1.0f, 1.0f, 1.0f), 38);
//
//        if (speedTexture)
//        {
//            DrawTexture(shader, speedTexture, mSpeedTextPos, 1.0f);
//            speedTexture->Unload();
//            delete speedTexture;
//        }
//    }
//
//    if (mFont)
//    {
//        //render the speed text (white color, 32-point size)
//        Texture* speedTexture = mFont->RenderText(mSpeedText, Vector3(1.0f, 1.0f, 1.0f), 32);
//        if (speedTexture)
//        {
//            //draw the texture
//            DrawTexture(shader, speedTexture, mSpeedTextPos, 1.0f);
//
//            //clean up the texture after rendering
//            speedTexture->Unload();
//            delete speedTexture;
//        }
//    }
//}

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
//	mHealthBar = r->GetTexture("Assets/HealthBar.png");
//	mRadar = r->GetTexture("Assets/Radar.png");
//	mCrosshair = r->GetTexture("Assets/Crosshair.png");
//	mCrosshairEnemy = r->GetTexture("Assets/CrosshairRed.png");
//	mBlipTex = r->GetTexture("Assets/Blip.png");
//	mRadarArrow = r->GetTexture("Assets/RadarArrow.png");
//}

HUD::HUD(Game* game, CarActor* player) //sameen
		:UIScreen(game)
	,mRadarRange(2000.0f)
	,mRadarRadius(92.0f)
	,mTargetEnemy(false)
{
	Renderer* r = mGame->GetRenderer();
	mHealthBar = r->GetTexture("Assets/HealthBar.png");
	mRadar = r->GetTexture("Assets/Radar.png");
	mCrosshair = r->GetTexture("Assets/Crosshair.png");
	mCrosshairEnemy = r->GetTexture("Assets/CrosshairRed.png");
	mBlipTex = r->GetTexture("Assets/Blip.png");
	mRadarArrow = r->GetTexture("Assets/RadarArrow.png");
}
HUD::~HUD()
{

}



void HUD::Update(float deltaTime)
{
	UIScreen::Update(deltaTime);
	UpdateCrosshair(deltaTime);
	UpdateRadar(deltaTime);
	UpdateHealthBar(deltaTime); // Call the function to update HP bar //sameen
}


void HUD::Draw(Shader* shader)
{
	// Crosshair
	//Texture* cross = mTargetEnemy ? mCrosshairEnemy : mCrosshair;
	//DrawTexture(shader, cross, Vector2::Zero, 2.0f);
	
	// Radar
	const Vector2 cRadarPos(-390.0f, 275.0f);
	DrawTexture(shader, mRadar, cRadarPos, 1.0f);
	// Blips
	for (Vector2& blip : mBlips)
	{
		DrawTexture(shader, mBlipTex, cRadarPos + blip, 1.0f);
	}
	// Radar arrow
	DrawTexture(shader, mRadarArrow, cRadarPos);
	
	//// Health bar
	DrawTexture(shader, mHealthBar, Vector2(-350.0f, -350.0f));
}

void HUD::AddTargetComponent(TargetComponent* tc)
{
	mTargetComps.emplace_back(tc);
}

void HUD::RemoveTargetComponent(TargetComponent* tc)
{
	auto iter = std::find(mTargetComps.begin(), mTargetComps.end(),
		tc);
	mTargetComps.erase(iter);
}

void HUD::UpdateHealthBar(float deltaTime) //sameen 
{
	int hp = mPlayer->GetHP(); // Access the player's HP directly
	Renderer* r = mGame->GetRenderer();

	// Select health bar texture based on HP range
	if (hp > 400)
	{
		mHealthBar = r->GetTexture("Assets/HealthBar.png");
	}
	else if (hp > 300)
	{
		mHealthBar = r->GetTexture("Assets/HealthBar80.png");
	}
	else if (hp > 200)
	{
		mHealthBar = r->GetTexture("Assets/HealthBar60.png");
	}
	else if (hp > 100)
	{
		mHealthBar = r->GetTexture("Assets/HealthBar40.png");
	}
	else if (hp > 0)
	{
		mHealthBar = r->GetTexture("Assets/HealthBar20.png");
	}
	else
	{
		mHealthBar = r->GetTexture("Assets/HealthBarEmpty.png");
	}
}


void HUD::UpdateCrosshair(float deltaTime)
{
	// Reset to regular cursor
	mTargetEnemy = false;
	// Make a line segment
	const float cAimDist = 5000.0f;
	Vector3 start, dir;
	mGame->GetRenderer()->GetScreenDirection(start, dir);
	LineSegment l(start, start + dir * cAimDist);
	// Segment cast
	PhysWorld::CollisionInfo info;
	if (mGame->GetPhysWorld()->SegmentCast(l, info))
	{
		// Is this a target?
		for (auto tc : mTargetComps)
		{
			if (tc->GetOwner() == info.mActor)
			{
				mTargetEnemy = true;
				break;
			}
		}
	}
}

void HUD::UpdateRadar(float deltaTime)
{
	//return;

	//// Clear blip positions from last frame
	//mBlips.clear();
	//
	//// Convert player position to radar coordinates (x forward, z up)
	//Vector3 playerPos = mGame->GetPlayer()->GetPosition();
	//Vector2 playerPos2D(playerPos.y, playerPos.x);
	//// Ditto for player forward
	//Vector3 playerForward = mGame->GetPlayer()->GetForward();
	//Vector2 playerForward2D(playerForward.x, playerForward.y);
	//
	//// Use atan2 to get rotation of radar
	//float angle = Math::Atan2(playerForward2D.y, playerForward2D.x);
	//// Make a 2D rotation matrix
	//Matrix3 rotMat = Matrix3::CreateRotation(angle);
	//
	//// Get positions of blips
	//for (auto tc : mTargetComps)
	//{
	//	Vector3 targetPos = tc->GetOwner()->GetPosition();
	//	Vector2 actorPos2D(targetPos.y, targetPos.x);
	//	
	//	// Calculate vector between player and target
	//	Vector2 playerToTarget = actorPos2D - playerPos2D;
	//	
	//	// See if within range
	//	if (playerToTarget.LengthSq() <= (mRadarRange * mRadarRange))
	//	{
	//		// Convert playerToTarget into an offset from
	//		// the center of the on-screen radar
	//		Vector2 blipPos = playerToTarget;
	//		blipPos *= mRadarRadius/mRadarRange;
	//		
	//		// Rotate blipPos
	//		blipPos = Vector2::Transform(blipPos, rotMat);
	//		mBlips.emplace_back(blipPos);
	//	}
	//}
}
