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
class CarActor : public AssimpActor //Renee
{
public:
	CarActor(class Game* game);

	void ActorInput(const uint8_t* keys) override;

	void SetVisible(bool visible);

	int GetHP() const { return HP; }//sameen
	float GetCurrentSpeed() const { return mCurrentSpeed; } //Mya: adding a getter for speedometer


private:
	float deltaTime;
	float mCurrentSpeed;
	float mSpeedIncrementTimer;
	float mForwardSpeed = 0.0f;
	float mTimeSinceLastIncrease = 0.0f;
	class MoveComponent* mMoveComp;
	class CarCamera* mCameraComp;
	class MeshComponent* mMeshComp;
	int HP = 500; //sameen
};
