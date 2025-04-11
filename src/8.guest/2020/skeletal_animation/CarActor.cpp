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
	//SetPosition(Vector3(3000, 3000, 0));
	SetScale(140.0);
	Quaternion q(Vector3::UnitZ, Math::Pi / 2);  // Rotate around Y-axis by 90 degrees
	SetRotationOffset(q);

	mMoveComp = new MoveComponent(this);
	mCameraComp = new CarCamera(this);
	mCameraComp->SnapToIdeal();
	deltaTime = (SDL_GetTicks() - game->mTicksCount) / 1000.0f; // Get elapsed time since last frame
	mCameraComp->SetHorzDist(350.0f);

	mHitBox = new BoxComponent(this);
	mHitBox->SetShouldRotate(true);
	mGame = game;
	HP = 500;
	/*NewSphere = new Actor(game);
	NewSphere2 = new Actor(game);*/
}

void CarActor::applyImpact(float impactSpeed) //Mya & Carsen
{
	int damage = int(impactSpeed * 0.25f);
	HP -= damage * 0.05; //further decrease the damage.
                        //if speed = 2000, 25% = 500. 5% of 500 = 25

	//Stun the car for a short period
	stunned = true;
	stunTimer = 1.5f; //stun duration in seconds

	//Apply knockback even if stunned
	mCurrentSpeed += impactSpeed;
	mMoveComp->SetForwardSpeed(mCurrentSpeed);
}

void CarActor::UpdateActor(float deltaTime)
{
	Actor::UpdateActor(deltaTime);

	if (stunned)
	{
		//while stunned, brake. 
		if (mCurrentSpeed > 0.0f)
		{
			mCurrentSpeed -= 100;
		}
		else if (mCurrentSpeed < 0.0f)
		{
			mCurrentSpeed += 100;
		}

		stunTimer -= deltaTime;
		if (stunTimer <= 0.0f)
		{
			stunned = false;
			stunTimer = 0.0f;
		}
	}

	if (collisionCooldown > 0.0f) //Carsen & Mya. Stop collision bugs.
		collisionCooldown -= deltaTime;
	//==================== boundary stuff. Taken from my Senior Project Game -- Carsen ===============wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwdwa
	Vector3 playerPos = GetPosition();
	const float maxDistance = 35000.0f;
	Vector3 PLPos = Vector3(0, 0, 0);
	static Vector3 lastValidPosition = GetPosition();
	// Boundary Check: Allow smooth sliding along the max distance
	Vector3 toCenter = playerPos - PLPos;  // Vector from payload to player
	float distance = toCenter.Length();

	if (distance > maxDistance)
	{
		//There is no scalar division?? Why not!?
		Vector3 direction = toCenter / distance; //Normalize to get movement direction
		playerPos = PLPos + direction * maxDistance; //player to boundary
	}

	// Update Position
	SetPosition(playerPos);

}

void CarActor::collisionDetect()
{
	//============== Collision stuff --- Carsen & Mya ===========================\\
	// Create and update the AABB for the FPSActor (camera) -- Carsen Mendoza
	// Get current actor center position
	Vector3 actorPosition = GetPosition();
	Vector3 sizeOfBox = Vector3(250, 250, 300);
	// Calculate AABB min/max based on center and extents
	Vector3 min = actorPosition - sizeOfBox;
	Vector3 max = actorPosition + sizeOfBox;

	// Create and set AABB
	AABB actorBox(min, max);
	mHitBox->SetObjectBox(actorBox);

	//NewSphere->SetPosition(mHitBox->GetObjectBox().mMin); //debug //Carsen & Mya
	//NewSphere->SetScale(5.0f);
	//MeshComponent* mc = new MeshComponent(NewSphere);
	//mc->SetMesh(mGame->GetRenderer()->GetMesh("Assets/Sphere.gpmesh"));

	//NewSphere2->SetPosition(mHitBox->GetObjectBox().mMax);
	//NewSphere2->SetScale(5.0f);
	//mc = new MeshComponent(NewSphere2);
	//mc->SetMesh(mGame->GetRenderer()->GetMesh("Assets/Sphere.gpmesh"));

	for each (CPUActor * cpu in mGame->GetCPUS())
	{
		if (Intersect(mHitBox->GetObjectBox(), cpu->getHitBox()->GetObjectBox()) && (collisionCooldown <= 0.0f))
		{
			//Get the player speed and the CPU speed to determine who damages / pushes who.
			float playerSpeed = getSpeed();
			float cpuSpeed = cpu->getSpeed();

			if (fabs(playerSpeed) > fabs(cpuSpeed))
			{
				//Player has more speed, transfer some speed or effect to CPU
				cpu->applyImpact(playerSpeed);
			}
			else if (fabs(cpuSpeed) > fabs(playerSpeed))
			{
				//CPU has more speed, transfer some speed or effect to player
				applyImpact(cpuSpeed);
			}
			else
			{
				//Equal speed — maybe bounce or apply minor effect to both?
				applyImpact(cpuSpeed * 0.5f);
				cpu->applyImpact(playerSpeed * 0.5f);
			}
			collisionCooldown = 0.5f;
		}
	}
}


void CarActor::ActorInput(const uint8_t* keys)
{
	//Still apply knockback speed no matter what -- Carsen & Mya
	mMoveComp->SetForwardSpeed(mCurrentSpeed);
	mMoveComp->SetAngularSpeed(0.0f); //default: no turning. 

	if (!stunned) //Carsen & Mya
	{
		// Speed parameters
		const float maxSpeed = 5500.0f;
		const float lowestSpeed = -2500.0f;
		const float speedIncrement = 5.0f;
		const float decelerationRate = 5.0f;

		float angularSpeed = 0.0f;

		// Movement controls
		if (keys[SDL_SCANCODE_W])
		{
			mCurrentSpeed += speedIncrement * deltaTime;
			if (mCurrentSpeed > maxSpeed)
				mCurrentSpeed = maxSpeed;
		}
		else if (keys[SDL_SCANCODE_S])
		{
			mCurrentSpeed -= speedIncrement * deltaTime;
			if (mCurrentSpeed < lowestSpeed)
				mCurrentSpeed = lowestSpeed;
		}
		else
		{
			if (mCurrentSpeed > 0)
			{
				mCurrentSpeed -= decelerationRate * deltaTime;
				if (mCurrentSpeed < 0)
					mCurrentSpeed = 0;
			}
			else if (mCurrentSpeed < 0)
			{
				mCurrentSpeed += decelerationRate * deltaTime;
				if (mCurrentSpeed > 0)
					mCurrentSpeed = 0;
			}
		}

		if (keys[SDL_SCANCODE_A])
		{
			angularSpeed = -Math::Pi;
		}
		if (keys[SDL_SCANCODE_D])
		{
			angularSpeed = Math::Pi;
		}

		mMoveComp->SetForwardSpeed(mCurrentSpeed);
		mMoveComp->SetAngularSpeed(angularSpeed);

		// Adjust horizontal distance of camera based on speed
		if (!Math::NearZero(mCurrentSpeed))
		{
			float time = SDL_GetTicks() * 0.1;
			mCameraComp->SetHorzDist(tanf(time));

		}
		else
		{
			mCameraComp->SetHorzDist(350.0f);
		}
	}

	// Always check collisions (even when stunned)
	collisionDetect();
}

void CarActor::SetVisible(bool visible)
{
	mMeshComp->SetVisible(visible);
}