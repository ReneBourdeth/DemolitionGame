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

    void SetCurrentSpeed(float speed) { mCurrentSpeed = speed; }
    void SetCar(CarActor* car) { mCar = car; }

protected:
    void UpdateSpeedometer(float deltaTime);
    void UpdateHealthBar(float deltaTime); //sameen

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
};