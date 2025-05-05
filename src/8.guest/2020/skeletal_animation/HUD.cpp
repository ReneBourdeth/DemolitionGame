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
#include <set> //Mya
#include <fstream>

HUD::HUD(Game* game)
    : UIScreen(game),
    mCurrentSpeed(0.0f),             //Mya
    mSpeedText("0 mph"),             //Mya
    mSpeedTextPos(-260.0f, -310.0f), //Mya: above health bar
    mLeaderboardPos(375.0f, 220.0f), //Mya: top right
    mCarsRemainingTitlePos(375.0f, 302.0f),  //Mya: top of leaderboard
    mCarsRemainingCountPos(370.0f, 280.0f),  //Mya: top of leaderboard
    mDamageFlashTimer(0.0f),         //Mya 
    mShowDamageFlash(false),         //Mya 
    mLastHealth(0),                  //Mya
    mBoostIconPos(-70.0f, -340.0f),  //Mya: right side of healthbar
    mBoostIconSize(80.0f),           //Mya
    mBoostTextPos(-25.0f, -355.0f),  //Mya
    mIsBoosting(false)               //Mya
{
    Renderer* r = mGame->GetRenderer();

    mFont = game->GetFont("Assets/slkscr.ttf"); //Mya: font retrieved from: https://www.fontsquirrel.com/fonts/list/classification/pixel
    mPauseOverlay = game->GetRenderer()->GetTexture("Assets/PauseOverlay.png");
    
    //Mya: Assests below drawn by me
    mHealthBar = r->GetTexture("Assets/5HealthBar.png"); 
    mDamageFlash= game->GetRenderer()->GetTexture("Assets/DamageFlash.png");
    mLeaderboardBG = game->GetRenderer()->GetTexture("Assets/LeaderboardBG.png");
    mBoostIcon = game->GetRenderer()->GetTexture("Assets/BoostIcon.png");
    mBoostCooldownIcon = game->GetRenderer()->GetTexture("Assets/BoostCooldown.png");
    mBoostActiveIcon = game->GetRenderer()->GetTexture("Assets/BoostActive.png");
    //-----------------------------------------------------------------------------//
}

HUD::~HUD()
{

}

void HUD::Update(float deltaTime)
{
    UIScreen::Update(deltaTime);
    UpdateSpeedometer(deltaTime);
    UpdateHealthBar(deltaTime);
    UpdateLeaderboard();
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
        float displaySpeed = fabsf(rawSpeed) * (275.0f / 9000.0f); //updated from 5500 since the TRUE max speed (including boost)
                                                                   //is 9K -- Carsen Mendoza
        //clamp to 0-275 range
        displaySpeed = (Math::Clamp(displaySpeed, 0.0f, 275.0f));

        if (rawSpeed < -1.0f) 
        {//display (R) if moving backwards
            mSpeedText = std::to_string(((int)(displaySpeed / 5)) + 22) + " mph (R)"; //add 20 to display speed... for realism -- Carsen
        }

        else 
        {
            mSpeedText = std::to_string(((int)(displaySpeed / 5)) + 22) + " mph"; //Same!!! -- Carsen
        }
    }

    else 
    {
        mSpeedText = "0 mph";
    }
}

//Mya
void HUD::UpdateLeaderboard()
{
    std::vector<LeaderboardEntry> newLeaderboard;

    if (mGame->GetPlayerCar())
    {
        LeaderboardEntry playerEntry;
        playerEntry.name = "You";
        playerEntry.isDestroyed = (mGame->GetPlayerCar()->GetHP() <= 0);
        newLeaderboard.push_back(playerEntry);
    }

    //Mya: using a set to track processed CPUs (prevents destroyed cars from disppearing from the leaderboard)
    std::set<int> processedCPUs;

    for (const auto& entry : mLeaderboard)
    {
        if (entry.name.find("CPU ") == 0)
        {
            //Mya: extract CPU number from name ("CPU 1" -> 1)
            size_t spacePos = entry.name.find(' ');
            if (spacePos != std::string::npos)
            {
                int cpuID = atoi(entry.name.substr(spacePos + 1).c_str());
                processedCPUs.insert(cpuID);
                newLeaderboard.push_back(entry);
            }
        }
    }

    for (auto cpu : mGame->GetCPUS())
    {
        int cpuID = cpu->getID();
        processedCPUs.insert(cpuID);

        bool found = false;
        for (auto& entry : newLeaderboard)
        {
            if (entry.name == "CPU " + std::to_string(cpuID))
            {
                entry.isDestroyed = (cpu->getHp() <= 0);
                found = true;
                break;
            }
        }

        if (!found)
        {
            LeaderboardEntry cpuEntry;
            cpuEntry.name = "CPU " + std::to_string(cpuID);
            cpuEntry.isDestroyed = (cpu->getHp() <= 0);
            newLeaderboard.push_back(cpuEntry);
        }
    }

    mLeaderboard = newLeaderboard;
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
            mDamageFlashTimer = 0.4f; //Mya: 0.4 seconds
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

//Mya
void HUD::DrawLeaderboard(Shader* shader)
{
    if (!mFont) return;
    //Mya: supported font sizes 
    const std::vector<int> supportedSizes = { 8,9,10,11,12,14,16,18,20,22 };

    //Mya: calculate the desired font size based on the amount of CPUs generated
    int desiredSize = MAX_FONT_SIZE;
    if (mLeaderboard.size() > MAX_ENTRIES)
    {
        float scale = MAX_ENTRIES / mLeaderboard.size();
        desiredSize = static_cast<int>(MAX_FONT_SIZE * scale);
        desiredSize = Math::Max(desiredSize, MIN_FONT_SIZE);
    }

    int fontSize = 22; //Mya: default fallback
    for (int size : supportedSizes)
    {
        if (size <= desiredSize)
        {
            fontSize = size;
        }
        else
        {
            break; //Mya: use last valid size
        }
    }

    float lineHeight = fontSize * 1.5f;
    Vector2 textPos(376.0f, 236.0f); 

    for (size_t i = 0; i < mLeaderboard.size(); i++)
    {
        const auto& entry = mLeaderboard[i];

        //Mya: white for active, red for destroyed
        Vector3 color = entry.isDestroyed ? Vector3(1.0f, 0.3f, 0.3f) : Vector3(1.0f, 1.0f, 1.0f);
        std::string entryText = entry.name + ": " + (entry.isDestroyed ? "DESTROYED" : "ACTIVE");

        Texture* textTex = mFont->RenderTextDirect(
            entryText,
            color,
            fontSize
        );

        if (textTex)
        {
            DrawTexture(shader, textTex, textPos);
            textPos.y -= lineHeight; 
            textTex->Unload();
            delete textTex;
        }
    }
}

//Mya
int HUD::CountActiveCars() const
{
    int activeCount = 0;

    if (mGame->GetPlayerCar() && mGame->GetPlayerCar()->GetHP() > 0)
    {
        activeCount++;
    }

    for (auto cpu : mGame->GetCPUS())
    {
        if (cpu->getHp() > 0)
        {
            activeCount++;
        }
    }
    return activeCount;
}

//Mya
void HUD::DrawTextWithBorder(Shader* shader, const std::string& text,
    const Vector2& pos, const Vector3& color,
    int fontSize, const Vector3& borderColor,
    float borderSize)
{
    if (!mFont) return;

    for (float x = -borderSize; x <= borderSize; x += borderSize)
    {
        for (float y = -borderSize; y <= borderSize; y += borderSize)
        {
            if (x != 0 || y != 0) 
            {
                Texture* borderTex = mFont->RenderTextDirect(
                    text,
                    borderColor,
                    fontSize
                );

                if (borderTex)
                {
                    DrawTexture(shader, borderTex, pos + Vector2(x, y));
                    borderTex->Unload();
                    delete borderTex;
                }
            }
        }
    }

    Texture* mainTex = mFont->RenderTextDirect(
        text,
        color,
        fontSize
    );

    if (mainTex)
    {
        DrawTexture(shader, mainTex, pos);
        mainTex->Unload();
        delete mainTex;
    }
}

//Mya
void HUD::Draw(Shader* shader)
{
    if (mDrawLeaderboard)
    {
        DrawTexture(shader, mLeaderboardBG, mLeaderboardPos);
        DrawLeaderboard(shader);

        //Mya: Leaderboard header
        if (mFont)
        {
            int activeCars = CountActiveCars();

            DrawTextWithBorder(shader,
                "CARS LEFT:",
                mCarsRemainingTitlePos,
                Vector3(1.0f, 1.0f, 1.0f), //Mya: font color
                24,                        //Mya: font size
                Vector3(0.0f, 0.0f, 0.0f), //Mya: black border
                1.5f);                     //Mya: border thickness

            std::string countText = std::to_string(activeCars);
            DrawTextWithBorder(shader,
                countText,
                mCarsRemainingCountPos,
                Vector3(1.0f, 1.0f, 1.0f),
                28,
                Vector3(0.0f, 0.0f, 0.0f),
                1.5f);
        }
    }

    //Mya: Boost icon implementation
    if (mCar && (mBoostIcon || mBoostCooldownIcon || mBoostActiveIcon))
    {
        bool isOnCooldown = (mCar->GetBoostTimer() > 0.0f);
        bool hasBoost = (mCar->GetBoost() > 0);
        bool isBoosting = mIsBoosting && hasBoost && !isOnCooldown;

        Texture* icon = isOnCooldown ? mBoostCooldownIcon :
            (isBoosting ? mBoostActiveIcon :
            (hasBoost ? mBoostIcon : mBoostCooldownIcon));

        if (icon)
        {
            //Mya: pulsing effect when boosting!
            float scale = 1.0f;
            if (isBoosting)
            {
                float pulse = 0.9f + 0.1f * sinf(SDL_GetTicks() * 0.01f);
                scale *= pulse;
            }

            DrawTexture(shader, icon, mBoostIconPos, scale);

            if (hasBoost && !isOnCooldown)
            {
                float boost = mCar->GetBoost();
                float boostPercent = (boost / 1500) * 100.0f;
                boostPercent = Math::Clamp(boostPercent, 0.0f, 100.0f); // Safety clamp

                std::string boostText = std::to_string(static_cast<int>(boostPercent)) + "%";

                Texture* textTex = mFont->RenderTextDirect(
                    boostText,
                    Vector3(1.0f, 1.0f, 1.0f),
                    20
                );

                if (textTex)
                {
                    DrawTexture(shader, textTex, mBoostTextPos);
                    textTex->Unload();
                    delete textTex;
                }
            }
        }
    }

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

     //Mya: wanted to put this in PauseMenu.cpp but it gave me issues so now it's here :D
     if (mGame->GetState() == Game::EPaused)
     {
        if (mPauseOverlay)
        {
            DrawTexture(shader, mPauseOverlay, Vector2::Zero, 1.0f);
        }

     }
}

