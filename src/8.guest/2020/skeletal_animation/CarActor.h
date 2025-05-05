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
#include "AudioComponent.h" //Rene

class CarActor : public AssimpActor //Rene
{
public:
	CarActor(class Game* game);

	void ActorInput(const uint8_t* keys) override;
	void UpdateActor(float deltaTime) override;
	void applyImpact(float impactSpeed, const Vector3& ImpactDirection); //Carsen / Mya

	int getSpeed() { return mCurrentSpeed; }

	void SetVisible(bool visible);
	BoxComponent* getHitBox() { return mHitBox; }

	int GetHP() const { return HP; }//sameen
	float GetCurrentSpeed() const { return mCurrentSpeed; } //Mya: adding a getter for speedometer
	CarCamera* getCamera() const { return mCameraComp; }
	//const Vector3& GetLastPosition() const { return mLastPosition; } //Carsen Mendoza
	int GetBoost() const { return boost; } //Mya
	float GetBoostTimer() const { return boostTimer; } //Mya

	class MoveComponent* mMoveComp;

	struct RewindState
	{					  //sameen
		Vector3 position;//sameen
		Quaternion rotation;//sameen
		float speed;//sameen
	};

	// rewind code
	//static const int kMaxRewindFrames = 180; // 3 seconds at 60fps //sameen
	static const int kMaxRewindFrames = 180; //5 seconds at 60fps //sameen

	std::vector<RewindState> mRewindBuffer; //sameen
	bool isRewinding = false;//sameen
	int rewindFrame = 0;//sameen


	Vector2 GetPosition2D() const; // Carsen Mendoza
	void SetForwardFrom2D(const Vector2& dir); // Carsen Mendoza
	Vector2 GetForward2D() const;
	Vector2 GetRight2D() const;
	int GetCones() { return coneStack; }
	void AddCones() { coneStack++; }



private:
	int coneStack = 0; //Carsen & Caden & Carson 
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
	//Carson
	// Sets the total amount of boost
	int boost = 2500;
	float boostTimer = 0; //Carsen --- if the player uses all boost, don't let them use it for the next ~10 seconds. 0 by default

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

	//Actor* ForwardBall;

	//for collisions with inanimate Objects --- Carsen Mendoza
	//Vector3 mLastPosition;

	//Audio components by Rene
	class AudioComponent* mAudioComp;
	bool mBoostKeyPressedLastFrame = false;
	SoundEvent mCarDrift;
	SoundEvent mCarStarting;
	SoundEvent mCarAcceleration;
	SoundEvent mCarHorn;
	SoundEvent mCarBoost;
	SoundEvent mCarRewind;

	//Anand
	class HPEffect* healthBar;
	class KaboomEffect* BlowUp;
	int mDeathFrames = 20;
	bool mIsDying = false;
	int beforeBlowingUpAgain = 200;

	bool isDead = false;
	std::vector<std::string> explosionSounds;
};
