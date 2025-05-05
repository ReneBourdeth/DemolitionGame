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
    void DrawLeaderboard(class Shader* shader); //Mya

    void SetCurrentSpeed(float speed) { mCurrentSpeed = speed; }
    void SetCar(CarActor* car) { mCar = car; }
    void SetBoostState(bool isActive) { mIsBoosting = isActive; } //Mya
    void SetDrawLeaderboard(bool drawYesOrNo) { mDrawLeaderboard = drawYesOrNo; } //Carsen & Mya
    bool GetDrawLeaderboard() { return mDrawLeaderboard; }

protected:
    void UpdateSpeedometer(float deltaTime);
    void UpdateHealthBar(float deltaTime); //sameen
    void UpdateLeaderboard(); //Mya
    int CountActiveCars() const; //Mya

    class Font* mFont;
    void DrawTextWithBorder(Shader* shader, const std::string& text, //Mya
        const Vector2& pos, const Vector3& color,
        int fontSize, const Vector3& borderColor,
        float borderSize);

    //Mya: speedometer data
    float mCurrentSpeed;     
    std::string mSpeedText; 
    Vector2 mSpeedTextPos;   
    CarActor* mCar = nullptr;

    //Mya: healthbar data
    class Texture* mHealthBar;
    class Texture* mDamageFlash;
    int mHealthState;  
    std::string mCurrentHealthTexturePath;
    float mDamageFlashTimer; 
    bool mShowDamageFlash; 
    int mLastHealth;

    //Mya: leaderboard data
    class Texture* mLeaderboardBG;
    class Texture* mLeaderboardRow;
    Vector2 mLeaderboardPos;
    Vector2 mCarsRemainingTitlePos;
    Vector2 mCarsRemainingCountPos;

    struct LeaderboardEntry 
    {
        std::string name;
        bool isDestroyed;
        bool wasCPU;
    };
    std::vector<LeaderboardEntry> mLeaderboard;

    //Carsen & Mya make leaderboard only show up when pressing TAB
    bool mDrawLeaderboard = false;

    float mLineHeight = 28.0f;

    const int MAX_FONT_SIZE = 22;  
    const int MIN_FONT_SIZE = 16;  
    const float MAX_ENTRIES = 8.0f; 

    //Mya: boost icon data
    Texture* mBoostIcon;          
    Texture* mBoostCooldownIcon;  
    Texture* mBoostActiveIcon;
    Vector2 mBoostIconPos;      
    float mBoostIconSize;
    Vector2 mBoostTextPos;
    bool mIsBoosting;

    //Mya
    Texture* mPauseOverlay;
};