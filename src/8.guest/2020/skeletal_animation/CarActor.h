// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "Actor.h"
#include "AssimpActor.h"
#include "BoxComponent.h"
#include "Game.h"

class CarActor : public AssimpActor //Renee
{
public:
	CarActor(class Game* game);

	void ActorInput(const uint8_t* keys) override;
	void UpdateActor(float deltaTime) override;

	void SetVisible(bool visible);

	int GetHP() const { return HP; }//sameen
	float GetCurrentSpeed() const { return mCurrentSpeed; } //Mya: adding a getter for speedometer


	class MoveComponent* mMoveComp;

private:
	float deltaTime;
	float mCurrentSpeed;
	float mSpeedIncrementTimer;
	float mForwardSpeed = 0.0f;
	float mTimeSinceLastIncrease = 0.0f;
	class CarCamera* mCameraComp;
	class MeshComponent* mMeshComp;

	//Testing with a single box component. -- Carsen Mendoza
	//Caden suggested instead of using 3 whole box components, we can use 1
	//and just look at the speed. Whatever object has the higher speed deals damage
	//unless that object is inanimate. 
	BoxComponent* mHitBox;
	Game* mGame;
	int mHP;
};
