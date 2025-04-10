// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
//
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "CarActor.h"
#include "MeshComponent.h"
#include "Game.h"
#include "Renderer.h"
#include "CarCamera.h"
#include "MoveComponent.h"
#include "AssimpAnimation.h"

CarActor::CarActor(::Game* game) //Rene && Justin && Anand
	: AssimpActor(game, "Assets/MonsterTruck.fbx", 30000.0, "Assets/RacingCar.png"),
	mCurrentSpeed(0.0f),
	mSpeedIncrementTimer(0.0f)
{

	SetScale(70.0);
	Quaternion q(Vector3::UnitZ, Math::Pi / 2);  // Rotate around Y-axis by 90 degrees
	SetRotationOffset(q);

	mMoveComp = new MoveComponent(this);
	mCameraComp = new CarCamera(this);
	mCameraComp->SnapToIdeal();
	deltaTime = (SDL_GetTicks() - game->mTicksCount) / 1000.0f; // Get elapsed time since last frame
	mCameraComp->SetHorzDist(350.0f);
	HP = 500;

	mHitBox = new BoxComponent(this);
	mHitBox->SetShouldRotate(true);
	mGame = game;
	NewSphere = new Actor(mGame);
	NewSphere2 = new Actor(mGame);
}

void CarActor::applyImpact(float impactSpeed)
{
	//Optional: scale the damage based on impact speed. Half the speed = damage
	int damage = int(impactSpeed * 0.5f);

	HP -= damage;

	// Optional effect: slightly knock back or slow down the car
	mCurrentSpeed -= 3*impactSpeed; // Dampens speed on hit, tweak as needed
	mMoveComp->SetForwardSpeed(mCurrentSpeed);
}

void CarActor::UpdateActor(float deltaTime)
{
	Actor::UpdateActor(deltaTime);
}

void CarActor::collisionDetect()
{
	//============== Collision stuff --- Carsen & Mya ===========================\\
	// Create and update the AABB for the FPSActor (camera) -- Carsen Mendoza
	// Get current actor center position
	Vector3 actorPosition = GetPosition();
	Vector3 sizeOfBox = Vector3(200, 200, 200);
	// Calculate AABB min/max based on center and extents
	Vector3 min = actorPosition - sizeOfBox;
	Vector3 max = actorPosition + sizeOfBox;

	// Create and set AABB
	AABB actorBox(min, max);
	mHitBox->SetObjectBox(actorBox);

	NewSphere->SetPosition(mHitBox->GetObjectBox().mMin); //debug
	NewSphere->SetScale(5.0f);
	MeshComponent* mc = new MeshComponent(NewSphere);
	mc->SetMesh(mGame->GetRenderer()->GetMesh("Assets/Sphere.gpmesh"));

	NewSphere2->SetPosition(mHitBox->GetObjectBox().mMax);
	NewSphere2->SetScale(5.0f);
	mc = new MeshComponent(NewSphere2);
	mc->SetMesh(mGame->GetRenderer()->GetMesh("Assets/Sphere.gpmesh"));

	for each (CPUActor * cpu in mGame->GetCPUS())
	{
		if (Intersect(mHitBox->GetObjectBox(), cpu->getHitBox()->GetObjectBox()))
		{
			//Get the player speed and the CPU speed to determine who damages / pushes who.
			float playerSpeed = getSpeed();
			float cpuSpeed = cpu->getSpeed();

			if (playerSpeed > cpuSpeed)
			{
				//Player has more speed, transfer some speed or effect to CPU
				cpu->applyImpact(playerSpeed);
				//Optionally reduce player speed or flag as aggressor
			}
			else if (cpuSpeed > playerSpeed)
			{
				// CPU has more speed, transfer some speed or effect to player
				applyImpact(cpuSpeed);
			}
			else
			{
				//Equal speed — maybe bounce or apply minor effect to both?
				applyImpact(cpuSpeed * 0.5f);
				cpu->applyImpact(playerSpeed * 0.5f);
			}
		}
	}
}


void CarActor::ActorInput(const uint8_t* keys)
{
	// Speed parameters
	const float maxSpeed = 3000.0f;   
	const float lowestSpeed = -2500.0f; 
	const float speedIncrement = 400.0f; 
	const float decelerationRate = 300.0f;

	float forwardSpeed = 0.0f;
	float angularSpeed = 0.0f;

	// Move forward when W is pressed
	if (keys[SDL_SCANCODE_W]) //Anand & Rene & Justin
	{
		mCurrentSpeed += speedIncrement * deltaTime;
		if (mCurrentSpeed > maxSpeed)
		{
			mCurrentSpeed = maxSpeed;
		}
	}

	// Reverse when S is pressed
	else if (keys[SDL_SCANCODE_S]) //Anand & Rene & Justin
	{
		mCurrentSpeed -= speedIncrement * deltaTime;
		if (mCurrentSpeed < lowestSpeed)
		{
			mCurrentSpeed = lowestSpeed; 
		}
	}

	else //Anand & Rene & Justin
	{
		if (mCurrentSpeed > 0)
		{
			mCurrentSpeed -= decelerationRate * deltaTime;
			if (mCurrentSpeed < 0)
				mCurrentSpeed = 0; //Stop
		}
		else if (mCurrentSpeed < 0)
		{
			mCurrentSpeed += decelerationRate * deltaTime;
			if (mCurrentSpeed > 0)
				mCurrentSpeed = 0; // Stop
		}
	}

	forwardSpeed = mCurrentSpeed;


	// Turning left/right
	if (keys[SDL_SCANCODE_A])
	{
		angularSpeed = -Math::Pi;
	}
	if (keys[SDL_SCANCODE_D])
	{
		angularSpeed = Math::Pi;
	}

	collisionDetect();

	forwardSpeed = mCurrentSpeed;
	// Apply movement
	mMoveComp->SetForwardSpeed(forwardSpeed);
	mMoveComp->SetAngularSpeed(angularSpeed); //Rene && Justin && Anand

	// Adjust horizontal distance of camera based on speed
	if (!Math::NearZero(forwardSpeed))
	{
		mCameraComp->SetHorzDist(400.0f);
	}
	else
	{
		mCameraComp->SetHorzDist(350.0f);
	}
}

void CarActor::SetVisible(bool visible)
{
	mMeshComp->SetVisible(visible);
}