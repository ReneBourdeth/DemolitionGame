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
	//Had to fix some issues with git -- Carsen Mendoza
	mHP = 500;
	mGame = game;
	//Quaternion q(Vector3::UnitY, -Math::Pi / 2); //Stands the model upright
	//SetRotation(q);
	//SetRotationOffset()

	SetScale(70.0);
	Quaternion q(Vector3::UnitZ, Math::Pi / 2);  // Rotate around Y-axis by 90 degrees
	SetRotationOffset(q);

	mMoveComp = new MoveComponent(this);
	mCameraComp = new CarCamera(this);
	mCameraComp->SnapToIdeal();
	deltaTime = (SDL_GetTicks() - game->mTicksCount) / 1000.0f; // Get elapsed time since last frame
	mCameraComp->SetHorzDist(350.0f);

	mHitBox = new BoxComponent(this);
	mHitBox->SetShouldRotate(true);
}

void CarActor::UpdateActor(float deltaTime)
{
	Actor::UpdateActor(deltaTime);


	//============== Collision stuff --- Carsen Mendoza ===========================\\
	// Create and update the AABB for the FPSActor (camera) -- Carsen Mendoza
	float actorWidth = 1500.0f;
	float actorHeight = 1500.0f;
	float actorDepth = 1500.0f;
	// Get the current position of the FPSActor
	Vector3 actorPosition = GetPosition();
	// Calculate the min and max points for the AABB based on the actor's position
	Vector3 min = actorPosition - Vector3(actorWidth / 2, actorHeight / 2, actorDepth / 2);
	Vector3 max = actorPosition + Vector3(actorWidth / 2, actorHeight / 2, actorDepth / 2);

	// Update the AABB -- Carsen Mendoza
	AABB actorBox(min, max);
	mHitBox->SetObjectBox(actorBox);

	for each (BoxComponent * OtherBox in mGame->GetHitBoxes())
	{
		if (Intersect(mHitBox->GetWorldBox(), OtherBox->GetWorldBox()))
		{
			//Carsen Mendoza --- Commented out because just a test. It works.
			//SetPosition(Vector3(1000000, 100000, 100000));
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
    //float mCurrentSpeed = 0.0f; //Mya: commented this out because it creates an issue where currentSpeed remains at 0.

    //Mya: reimplemented the speed increment timer. without it, the speedometer jumps from 0 to max speed with no in between.
    // Track time for acceleration
    mSpeedIncrementTimer += deltaTime; //Anand & Rene & Justin

    // Move forward when W is pressed
    if (keys[SDL_SCANCODE_W]) //Anand & Rene & Justin
    {
        if (mSpeedIncrementTimer >= 0.2f) // Increase speed every 0.2s
        {
            mCurrentSpeed += speedIncrement;
            if (mCurrentSpeed > maxSpeed)
            {
                mCurrentSpeed = maxSpeed;
            }
            mSpeedIncrementTimer = 0.0f; // Reset timer
        }
    }
    // Reverse when S is pressed
    else if (keys[SDL_SCANCODE_S]) //Anand & Rene & Justin
    {
        if (mSpeedIncrementTimer >= 0.2f)
        {
            mCurrentSpeed -= speedIncrement;
            if (mCurrentSpeed < lowestSpeed)
            {
                mCurrentSpeed = lowestSpeed;
            }
            mSpeedIncrementTimer = 0.0f; // Reset timer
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

    // Apply movement 
    mMoveComp->SetForwardSpeed(forwardSpeed);
    mMoveComp->SetAngularSpeed(angularSpeed); //Rene && Justin && Anand

    // Camera distance adjustment 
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