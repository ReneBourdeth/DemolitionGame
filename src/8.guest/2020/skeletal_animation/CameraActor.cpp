// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "CameraActor.h"
#include "MoveComponent.h"
#include "SDL/SDL_scancode.h"
#include "Renderer.h"
#include "Game.h"
#include <iostream>

CameraActor::CameraActor(Game* game)
	:Actor(game)
{
	mMoveComp = new MoveComponent(this);
}

void CameraActor::UpdateActor(float deltaTime)
{
	Actor::UpdateActor(deltaTime);

	//Constants -- Carsen Mendoza
	const float gravity = -1450.0f; //Gravity
	const float groundHeight = 425.0f; // Ground level
	const float terminalVelocity = -35000.0f; // Max fall speed

	//Apply Gravity AND Jumping together. EASIER -- CARSEN MENDOZA
	if (!mGrounded)
	{
		mUPnDOWNSpeed += gravity * deltaTime; //Gravity affects movement
		if (mUPnDOWNSpeed < terminalVelocity)
		{
			mUPnDOWNSpeed = terminalVelocity; //Cap fall speed -- CARSEN MENDOZA
		}
	}

	// Compute new camera position
	Vector3 cameraPos = GetPosition();
	cameraPos.z += mUPnDOWNSpeed * deltaTime; // Apply vertical movement

	// Ground Collision Check
	if (cameraPos.z <= groundHeight)
	{
		cameraPos.z = groundHeight; //Stop at ground level -- CARSEN MENDOZA
		mUPnDOWNSpeed = 0.0f; //Reset vertical movement -- CARSEN MENDOZA
		mGrounded = true;  //Allow jumping again -- CARSEN MENDOZA 2/27/2025
	}

	// Update Position
	SetPosition(cameraPos);

	// Compute Camera View Matrix
	Vector3 target = GetPosition() + GetForward() * 100.0f;
	Vector3 up = Vector3::UnitZ;
	Matrix4 view = Matrix4::CreateLookAt(cameraPos, target, up);
	GetGame()->GetRenderer()->SetViewMatrix(view);
}

void CameraActor::ActorInput(const uint8_t* keys)
{
	float forwardSpeed = 0.0f;
	float mStrafeSpeed = 0.0f; // CARSEN MENDOZA. Added a strafeSpeed component to MoveComponent so we can used WASD for
	// forward, back, left, right movement. Angular speed will be delegated to the mouse.
// wasd movement
// walking foward -- backwards.
	if (keys[SDL_SCANCODE_W])
	{
		forwardSpeed += 4000.0f; //Changed 1200 to 1600 for a faster pace!
	}							 //Changed from 1600 to 2000 for a test
	if (keys[SDL_SCANCODE_S])
	{
		forwardSpeed -= 4000.0f;
	}

	// Strafing left -- right CARSEN MENDOZA
	if (keys[SDL_SCANCODE_A])
	{
		mStrafeSpeed -= 4000.0f;
	}
	if (keys[SDL_SCANCODE_D])
	{
		mStrafeSpeed += 4000.0f;
	}
	if (keys[SDL_SCANCODE_SPACE])
	{
		//Apply gravity if grounded -- Carsen Mendoza
			mUPnDOWNSpeed = 2600.0f;
			mGrounded = false;
	}

	mMoveComp->SetForwardSpeed(forwardSpeed);
	mMoveComp->SetStrafeSpeed(mStrafeSpeed);
	//mMoveComp->SetAngularSpeed(angularSpeed);
	//CARSEN MENDOZA Commented this out. ^^
	//so we can delegate mouse-movement to camera tilt.
	int mouseX, mouseY;
	SDL_GetRelativeMouseState(&mouseX, &mouseY);

	//Mouse sensitivity
	float mouseSensitivity = 0.0035f;

	//TESTING showed that we need to clamp mouse movement. I'm going to do that here. CARSEN MENDOZA
	// ====================== Everything from here on down is Carsen Mendoza, pretty much. ============================== //
	//Get window size
	int windowWidth, windowHeight;
	SDL_GetWindowSize(SDL_GL_GetCurrentWindow(), &windowWidth, &windowHeight);

	//Smooth input using a simple low-pass filter
	static float smoothYaw = 0.0f;
	static float smoothPitch = 0.0f;
	float smoothingFactor = 0.1f;

	//Apply smoothing
	smoothYaw = (mouseX * mouseSensitivity) * smoothingFactor + (smoothYaw * (1.0f - smoothingFactor));
	smoothPitch = (mouseY * mouseSensitivity) * smoothingFactor + (smoothPitch * (1.0f - smoothingFactor));

	//Apply yaw and pitch rotations using the new smoothing values
	mMoveComp->AddYawAndPitch(smoothYaw, smoothPitch);
}