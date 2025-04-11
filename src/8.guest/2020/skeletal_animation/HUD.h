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

    //Mya: speedometer data
    float mCurrentSpeed;     
    std::string mSpeedText; 
    Vector2 mSpeedTextPos;   
    CarActor* mCar = nullptr;

    //Mya: healthbar data
    int mHealthState;  
    std::string mCurrentHealthTexturePath; 
};














//Mya: keep this here for now for reference

//class HUD : public UIScreen
//{
//public:
//	// (Lower draw order corresponds with further back)
//	HUD(class Game* game);
//	~HUD();
//
//	void Update(float deltaTime) override;
//	void Draw(class Shader* shader) override;
//	
//	void AddTargetComponent(class TargetComponent* tc);
//	void RemoveTargetComponent(class TargetComponent* tc);
//	void UpdateHealthBar(float deltaTime);
//protected:
//	void UpdateCrosshair(float deltaTime);
//	void UpdateRadar(float deltaTime);
//	
//	class Texture* mHealthBar;
//	class Texture* mRadar;
//	class Texture* mCrosshair;
//	class Texture* mCrosshairEnemy;
//	class Texture* mBlipTex;
//	class Texture* mRadarArrow;
//	
//	// All the target components in the game
//	std::vector<class TargetComponent*> mTargetComps;
//	// 2D offsets of blips relative to radar
//	std::vector<Vector2> mBlips;
//	// Adjust range of radar and radius
//	float mRadarRange;
//	float mRadarRadius;
//	// Whether the crosshair targets an enemy
//	bool mTargetEnemy;
//};


//#pragma once
//#include "UIScreen.h"
//#include "CarActor.h"
//#include <vector>
//class HUD : public UIScreen
//{
//public:
//    HUD(class Game* game, class CarActor* player);
//    HUD(Game* game);
//    // Modify constructor to accept player
//    ~HUD();
//
//    void Update(float deltaTime) override;
//    void Draw(class Shader* shader) override;
//
//    void AddTargetComponent(class TargetComponent* tc);
//    void RemoveTargetComponent(class TargetComponent* tc);
//    void SetVisible(bool visible);
//    //void UpdateHealthBar(float deltaTime);  // Method to update health bar //sameen
//
//protected:
//    void UpdateCrosshair(float deltaTime);
//    void UpdateRadar(float deltaTime);
//    void UpdateHealthBar(float deltaTime);//sameen
//
//    class Texture* mHealthBar;
//    class Texture* mRadar;
//    class Texture* mCrosshair;
//    class Texture* mCrosshairEnemy;
//    class Texture* mBlipTex;
//    class Texture* mRadarArrow;
//
//    CarActor* mPlayer; // Store the player CarActor
//
//    std::vector<class TargetComponent*> mTargetComps;
//    std::vector<Vector2> mBlips;
//    float mRadarRange;
//    float mRadarRadius;
//    bool mTargetEnemy;
//    Game* mGame;
//    class MeshComponent* mMeshComp;
//
// 
//};
