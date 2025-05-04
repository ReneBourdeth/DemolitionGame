// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

//modified by Mya & Sameen

#pragma once
#include "UIScreen.h"
#include <vector>

class CarActor;

class HUD : public UIScreen
{
public:
    // (Lower draw order corresponds with further back)
    HUD(class Game* game);
    ~HUD();

    void Update(float deltaTime) override;
    void Draw(class Shader* shader) override;
    void DrawLeaderboard(class Shader* shader);

    void SetCurrentSpeed(float speed) { mCurrentSpeed = speed; }
    void SetCar(CarActor* car) { mCar = car; }

protected:
    void UpdateSpeedometer(float deltaTime);
    void UpdateHealthBar(float deltaTime); //sameen
    void UpdateLeaderboard(); //Mya

    class Font* mFont;
    class Texture* mHealthBar;
    class Texture* mDamageFlash;

    //Mya: speedometer data
    float mCurrentSpeed;     
    std::string mSpeedText; 
    Vector2 mSpeedTextPos;   
    CarActor* mCar = nullptr;

    //Mya: healthbar data
    int mHealthState;  
    std::string mCurrentHealthTexturePath;
    float mDamageFlashTimer; 
    bool mShowDamageFlash; 
    int mLastHealth;

    //Mya: leaderboard data
    class Texture* mLeaderboardBG;
    class Texture* mLeaderboardRow;
    Vector2 mLeaderboardPos;

    struct LeaderboardEntry 
    {
        std::string name;
        bool isDestroyed;
        bool wasCPU;
    };
    std::vector<LeaderboardEntry> mLeaderboard;

    Vector2 mTextOffset = Vector2(-7.0f, -250.0f); // Text position relative to BG
    float mLineHeight = 28.0f;

    void LoadLeaderboardNames();
    std::vector<std::string> mLeaderboardNames;

    const int MAX_FONT_SIZE = 24;  // Normal size
    const int MIN_FONT_SIZE = 16;  // Smallest we'll go
    const float MAX_ENTRIES = 8.0f; // When we start scaling down
};