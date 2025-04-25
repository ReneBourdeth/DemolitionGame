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
#include "CPUActor.h"
#include "Texture.h"
#include "SoundEvent.h"

class CarActor : public AssimpActor //Renee
{
public:
	CarActor(class Game* game);

	void ActorInput(const uint8_t* keys) override;
	void UpdateActor(float deltaTime) override;
	void applyImpact(float impactSpeed); //Carsen / Mya

	int getSpeed() { return mCurrentSpeed; }

	void SetVisible(bool visible);
	BoxComponent* getHitBox() { return mHitBox; }

	int GetHP() const { return HP; }//sameen
	float GetCurrentSpeed() const { return mCurrentSpeed; } //Mya: adding a getter for speedometer
	CarCamera* getCamera() const { return mCameraComp; }

	class MoveComponent* mMoveComp;

private:
	void collisionDetect();
	int HP;
	float deltaTime;
	float mAccelTimer = 0.0f;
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

	//For crashouts.
	bool stunned = false; //Carsen & Mya
	float stunTimer = 0.0f; //duration left for being stunned
	float collisionCooldown = 0.0f; //This stops collisions from happening multiple times a frame.

	Actor* Shadow;
	Texture* ShadowTexture;

	//Audio components by Rene
	class AudioComponent* mAudioComp;
	SoundEvent mCarDrift;
	SoundEvent mCarStarting;
	SoundEvent mCarAcceleration;
	SoundEvent mCarHorn;
};
