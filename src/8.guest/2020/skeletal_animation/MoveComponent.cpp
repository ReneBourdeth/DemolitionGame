// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "MoveComponent.h"
#include "Actor.h"

MoveComponent::MoveComponent(class Actor* owner, int updateOrder)
	:Component(owner, updateOrder)
	, mForwardSpeed(0.0f)
	, mAngularSpeed(0.0f)
	//, mDownSpeed(-9.8f) //Negative downSpeed so the camera will go straight down... Gravity! -- Carsen Mendoza.
	, mYaw(0.0f)		  //I commented it out to put it in MoveComponent after some thought.
	, mPitch(0.0f)		//Added these lines to follow convention! -- Carsen Mendoza!

{
	
}

void MoveComponent::Update(float deltaTime)
{
	if (!Math::NearZero(mAngularSpeed))
	{		Quaternion rot = mOwner->GetRotation();
		float angle = mAngularSpeed * deltaTime;
		// Create quaternion for incremental rotation
		// (Rotate about up axis)
		Quaternion inc(Vector3::UnitZ, angle);
		// Concatenate old and new quaternion
		rot = Quaternion::Concatenate(rot, inc);
		mOwner->SetRotation(rot);
	}

	if (!Math::NearZero(mForwardSpeed) || !Math::NearZero(mStrafeSpeed))
	{
		Vector3 pos = mOwner->GetPosition();

		Vector3 moveForward = mUseOverride ? mForwardOverride : mOwner->GetForward();
		Vector3 moveStrafe = mUseStrafeOverride ? mStrafeOverride : mOwner->GetRight();

		pos += moveForward * mForwardSpeed * deltaTime;
		pos += moveStrafe * mStrafeSpeed * deltaTime;

		mOwner->SetPosition(pos);
	}

	//We don't mess with gravity in move component because... Idk what all uses move component. I wouldn't want anything
	//to have gravity if it shouldn't. Instead, we put it in CamerActor. -- Carsen Mendoza

}

// Helper function to create quaternion from axis-angle -- ChatGPT
// ChatGPT told me the formula for the function below:
// q=(xsin(O/2),ysin(O/2),zsin(O/2),cos(O/2)) --- Where O = theta. (can't put it here because it won't save.)
Quaternion CreateQuaternionFromAxisAngle(const Vector3& axis, float angle) //CARSEN MENDOZA
{
	float halfAngle = angle * 0.5f;
	float sinHalfAngle = sin(halfAngle);

	return Quaternion(
		axis.x * sinHalfAngle,
		axis.y * sinHalfAngle,
		axis.z * sinHalfAngle,
		cos(halfAngle)
	);
}

void MoveComponent::AddYawAndPitch(float yawAmount, float pitchAmount) //CARSEN MENDOZA
{
	//Update yaw and pitch with the new amounts
	mYaw += yawAmount;
	mPitch += pitchAmount;

	//Define the max/min pitch limits (in radians)
	const float maxPitch = Math::ToRadians(85.0f);
	const float minPitch = Math::ToRadians(-85.0f);

	//Clamp the pitch to the defined range
	mPitch = Math::Clamp(mPitch, minPitch, maxPitch);

	//Create yaw rotation
	Quaternion yawRotation = CreateQuaternionFromAxisAngle(Vector3::UnitZ, mYaw);
	//Create pitch rotation
	Quaternion pitchRotation = CreateQuaternionFromAxisAngle(Vector3::UnitY, mPitch);

	//Apply yaw and pitch rotations to the current rotation
	Quaternion finalRotation = Quaternion::Concatenate(pitchRotation, yawRotation);

	//Apply the final rotation to the camera
	mOwner->SetRotation(finalRotation);
}

void MoveComponent::SetForwardOverride(const Vector3& dir)
{
	mForwardOverride = dir;
	mUseOverride = true;
}

void MoveComponent::SetStrafeOverride(const Vector3& dir)
{
	mStrafeOverride = dir;
	mUseStrafeOverride = true;
}

void MoveComponent::ClearStrafeOverride()
{
	mUseStrafeOverride = false;
}

void MoveComponent::ClearForwardOverride()
{
	mUseOverride = false;
}