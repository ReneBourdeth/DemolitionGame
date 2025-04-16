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
    mSpeedTextPos(-260.0f, -310.0f), //Mya: position above health bar
    mDamageFlashTimer(0.0f),         
    mShowDamageFlash(false),         
    mLastHealth(0)                   
{
    Renderer* r = mGame->GetRenderer();

    mFont = game->GetFont("Assets/slkscr.ttf"); //Mya: font retrieved from: https://www.fontsquirrel.com/fonts/list/classification/pixel
    mHealthBar = r->GetTexture("Assets/5HealthBar.png"); //Mya: Health bar drawn by me
    mDamageFlash= game->GetRenderer()->GetTexture("Assets/DamageFlash.png");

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
    //const float maxSpeed = 5500.0f;
    //const float lowestSpeed = -2500.0f;
    if (mCar)
    {
        //get raw speed from CarActor (-2500 to 5500)
        float rawSpeed = mCar->GetCurrentSpeed(); 

        //scale to display speed (0-275)
        float displaySpeed = fabsf(rawSpeed) * (275.0f / 5500.0f);

        //clamp to 0-275 range
        displaySpeed = Math::Clamp(displaySpeed, 0.0f, 275.0f);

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
        int currentHP = mCar->GetHP();

        //Mya: check for damage taken
        if (currentHP < mLastHealth)
        {
            mShowDamageFlash = true;
            mDamageFlashTimer = 0.3f; //Mya: 0.3 seconds
        }
        mLastHealth = currentHP;

        //Mya: update flash timer
        if (mDamageFlashTimer > 0)
        {
            mDamageFlashTimer -= deltaTime;
            if (mDamageFlashTimer <= 0)
            {
                mShowDamageFlash = false;
            }
        }

        Renderer* r = mGame->GetRenderer();
        const char* healthTexturePath; 

        if (currentHP <= 0)
        {
            healthTexturePath = "Assets/0HealthBar.png";
            mHealthState = 0;
        }
        else if (currentHP <= 100)
        {
            healthTexturePath = "Assets/1HealthBar.png";
            mHealthState = 1;
        }
        else if (currentHP <= 200)
        {
            healthTexturePath = "Assets/2HealthBar.png";
            mHealthState = 2;
        }
        else if (currentHP <= 300)
        {
            healthTexturePath = "Assets/3HealthBar.png";
            mHealthState = 3;
        }
        else if (currentHP <= 400)
        {
            healthTexturePath = "Assets/4HealthBar.png";
            mHealthState = 4;
        }
        else 
        {
            healthTexturePath = "Assets/5HealthBar.png";
            mHealthState = 5;
        }

        //Mya: load the appropriate texture 
        if (mCurrentHealthTexturePath != healthTexturePath)
        {
            mHealthBar = r->GetTexture(healthTexturePath);
            mCurrentHealthTexturePath = healthTexturePath;
        }
    }
}

void HUD::Draw(Shader* shader)
{
    //Mya: health bar with red flash when damage is taken
    if (mHealthBar)
    {
        Vector2 healthBarPos(-300.0f, -350.0f);
        DrawTexture(shader, mHealthBar, healthBarPos);

        if (mShowDamageFlash && mDamageFlash)
        {
            float pulse = sinf(SDL_GetTicks() * 0.01f) * 0.25f + 0.75f;
            float alpha = pulse * (mDamageFlashTimer / 0.3f);

            DrawTexture(shader, mDamageFlash, healthBarPos);
        }
    }

    if (mFont)
    {
        //Mya: direct rending method from font.cpp
        Texture* speedTexture = mFont->RenderTextDirect(mSpeedText, Vector3(1.0f, 1.0f, 1.0f), 42);

        if (speedTexture)
        {
            DrawTexture(shader, speedTexture, mSpeedTextPos, 1.0f);
            speedTexture->Unload();
            delete speedTexture;
        }
    }
}
