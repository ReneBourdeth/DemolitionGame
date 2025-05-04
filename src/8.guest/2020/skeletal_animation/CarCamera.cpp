// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "CarCamera.h"
#include "Actor.h"
#include "boneTransform.h"
#include "Game.h"
#include "CarActor.h"

CarCamera::CarCamera(CarActor* owner) //Rene && Justin && Anand
	:CameraComponent(owner)
	, mHorzDist(650.0f)
	, mVertDist(450.0f)
	, mTargetDist(400.0f)
	, mSpringConstant(64.0f)
{
	mOwner = owner;
}

void CarCamera::Update(float deltaTime) //Rene && Justin && Anand
{
	if(mOwner->GetHP() < 1)
	{
		//camera should zoom out when you die so you can see more. -- Carsen
		mHorzDist = 4500.0f;
		mVertDist = 1850.0f;
		mTargetDist = 1800.0f;
	}
	CameraComponent::Update(deltaTime);
	// Compute dampening from spring constant
	float dampening = 2.0f * Math::Sqrt(mSpringConstant);
	// Compute ideal position
	Vector3 idealPos = ComputeCameraPos();
	// Compute difference between actual and ideal
	Vector3 diff = mActualPos - idealPos;
	// Compute acceleration of spring
	Vector3 acel = -mSpringConstant * diff -
		dampening * mVelocity;
	// Update velocity
	mVelocity += acel * deltaTime;
	// Update actual camera position
	mActualPos += mVelocity * deltaTime;
	// Target is target dist in front of owning actor
	Vector3 target = mOwner->GetPosition() +
		mOwner->GetForward() * mTargetDist;
	// Use actual position here, not ideal
	Matrix4 view = Matrix4::CreateLookAt(mActualPos, target,
		Vector3::UnitZ);
	SetViewMatrix(view);
}

void CarCamera::SnapToIdeal() //Rene && Justin && Anand
{
	// Set actual position to ideal
	mActualPos = ComputeCameraPos();
	// Zero velocity
	mVelocity = Vector3::Zero;
	// Compute target and view
	Vector3 target = mOwner->GetPosition() +
		mOwner->GetForward() * mTargetDist;
	// Use actual position here, not ideal
	Matrix4 view = Matrix4::CreateLookAt(mActualPos, target,
		Vector3::UnitZ);
	SetViewMatrix(view);
}

Vector3 CarCamera::ComputeCameraPos() const //Rene && Justin && Anand
{
	// Set camera position behind and above owner
	Vector3 cameraPos = mOwner->GetPosition();
	cameraPos -= mOwner->GetForward() * mHorzDist;
	cameraPos += Vector3::UnitZ * mVertDist;
	return cameraPos;
}
