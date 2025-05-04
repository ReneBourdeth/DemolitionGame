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
    mCurrentSpeed(0.0f),
    mSpeedText("0 mph"),
    mSpeedTextPos(-260.0f, -310.0f), //Mya: position above health bar
    mLeaderboardPos(-375.0f, 220.0f),
    mDamageFlashTimer(0.0f),         
    mShowDamageFlash(false),         
    mLastHealth(0)                   
{
    Renderer* r = mGame->GetRenderer();

    mFont = game->GetFont("Assets/slkscr.ttf"); //Mya: font retrieved from: https://www.fontsquirrel.com/fonts/list/classification/pixel
    mHealthBar = r->GetTexture("Assets/5HealthBar.png"); //Mya: Health bar drawn by me
    mDamageFlash= game->GetRenderer()->GetTexture("Assets/DamageFlash.png");
    mLeaderboardBG = game->GetRenderer()->GetTexture("Assets/LeaderboardBG.png");

    if (!mFont)
    {
        SDL_Log("Failed to load font for HUD.");
    }

    if (!mLeaderboardBG)
    {
        SDL_Log("Failed to load leaderboard background.");
    }

    LoadLeaderboardNames();
}

HUD::~HUD()
{

}

//Mya
void HUD::LoadLeaderboardNames()
{
    mLeaderboardNames.clear();

    //open the file
    std::ifstream file("Assets/CPUNames.txt");
    if (!file.is_open())
    {
        SDL_Log("Failed to open leaderboard names file");
        return;
    }

    //read each line
    std::string name;
    while (std::getline(file, name))
    {
        if (!name.empty())  //skip empty lines
        {
            mLeaderboardNames.push_back(name);
        }
    }
    file.close();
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
        float displaySpeed = fabsf(rawSpeed) * (275.0f / 5500.0f);

        //clamp to 0-275 range
        displaySpeed = Math::Clamp(displaySpeed, 0.0f, 275.0f);

        if (rawSpeed < -1.0f) 
        {//display (R) if moving backwards
            mSpeedText = std::to_string((int)displaySpeed / 5) + " mph (R)";
        }

        else 
        {
            mSpeedText = std::to_string((int)displaySpeed / 5) + " mph";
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
    // Create a new temporary leaderboard
    std::vector<LeaderboardEntry> newLeaderboard;

    // Add player first
    if (mGame->GetPlayerCar())
    {
        LeaderboardEntry playerEntry;
        playerEntry.name = "Player";
        playerEntry.isDestroyed = (mGame->GetPlayerCar()->GetHP() <= 0);
        newLeaderboard.push_back(playerEntry);
    }

    // Track which CPUs we've processed using a std::set
    std::set<int> processedCPUs;

    // First add existing entries (to preserve destroyed CPUs)
    for (const auto& entry : mLeaderboard)
    {
        if (entry.name.find("CPU ") == 0) // If it's a CPU entry
        {
            // Extract CPU number from name ("CPU 1" -> 1)
            size_t spacePos = entry.name.find(' ');
            if (spacePos != std::string::npos)
            {
                int cpuID = atoi(entry.name.substr(spacePos + 1).c_str());
                processedCPUs.insert(cpuID);
                newLeaderboard.push_back(entry);
            }
        }
    }

    // Then add/update active CPUs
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

    // Replace old leaderboard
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

void HUD::DrawLeaderboard(Shader* shader)
{
    if (!mFont) return;

    // Supported font sizes (sorted ascending)
    const std::vector<int> supportedSizes = { 8,9,10,11,12,14,16,18,20,22 };

    // Calculate desired font size
    int desiredSize = MAX_FONT_SIZE; // Start with maximum size
    if (mLeaderboard.size() > MAX_ENTRIES)
    {
        float scale = MAX_ENTRIES / mLeaderboard.size();
        desiredSize = static_cast<int>(MAX_FONT_SIZE * scale);
        desiredSize = Math::Max(desiredSize, MIN_FONT_SIZE);
    }

    // Find closest supported font size (rounding down)
    int fontSize = 24; // Default fallback
    for (int size : supportedSizes)
    {
        if (size <= desiredSize)
        {
            fontSize = size;
        }
        else
        {
            break; // Use last valid size
        }
    }

    // Calculate spacing and position 
    float lineHeight = fontSize * 1.5f;
    Vector2 textPos(-370.0f, 242.0f); 

    // Draw all entries with active/destroyed states
    for (size_t i = 0; i < mLeaderboard.size(); i++)
    {
        const auto& entry = mLeaderboard[i];

        //White for active, red for destroyed
        Vector3 color = entry.isDestroyed ? Vector3(1.0f, 0.3f, 0.3f) : Vector3(1.0f, 1.0f, 1.0f);
        std::string entryText = entry.name + ": " + (entry.isDestroyed ? "DESTROYED" : "ACTIVE");

        // Create text texture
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

void HUD::Draw(Shader* shader)
{
    
    DrawTexture(shader, mLeaderboardBG, mLeaderboardPos);

    DrawLeaderboard(shader);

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
