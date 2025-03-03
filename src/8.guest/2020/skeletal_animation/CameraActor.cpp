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

CameraActor::CameraActor(Game* game)
	:Actor(game)
{
	mMoveComp = new MoveComponent(this);
}

void CameraActor::UpdateActor(float deltaTime)
{
	Actor::UpdateActor(deltaTime);
	
	//Here, I want to calculate the gravity
	const float gravity = -8500.0f; // Earth's gravity, for now.
	const float groundHeight = 300.0f; //will need some fine tuning
	const float terminalVelocity = -2000.0f; //Fall speed
	if (!mGrounded)
	{
		mDownSpeed += gravity * deltaTime; //Accelerate downward
		if (mDownSpeed < terminalVelocity)
		{
			mDownSpeed = terminalVelocity;
		}
	}
	mDownSpeed += gravity * deltaTime; //Accelerate downward -- Carsen Mendoza

	//Compute new camera from this actor
	// Compute new camera position
	Vector3 cameraPos = GetPosition();
	cameraPos.z += mDownSpeed * deltaTime; //Apply Gravity Carsen Mendoza

	//note to self, add a check to make sure we don't fall through the ground.
	if (cameraPos.z <= groundHeight)
	{
		cameraPos.z = groundHeight; //Stop on the ground
		mDownSpeed = 0.0f; //Reset downward speed
		mGrounded = true;  //and... Allow jumping again! -- Carsen Mendoza
	}

	SetPosition(cameraPos); //Had SetPosition out of order here, so target was getting generated incorrectly!
							//Glad I caught that! That would've been a headache to find later -- Carsen Mendoza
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
		forwardSpeed += 3000.0f; //Changed 1200 to 1600 for a faster pace!
	}							 //Changed from 1600 to 2000 for a test
	if (keys[SDL_SCANCODE_S])
	{
		forwardSpeed -= 3000.0f;
	}

	// Strafing left -- right CARSEN MENDOZA
	if (keys[SDL_SCANCODE_A])
	{
		mStrafeSpeed -= 3000.0f; 
	}
	if (keys[SDL_SCANCODE_D])
	{
		mStrafeSpeed += 3000.0f;
	}
	if (keys[SDL_SCANCODE_SPACE]) 
	{
		//Apply gravity if grounded -- Carsen Mendoza
		if (mGrounded)
		{
			mUpSpeed = 2600.0f;
			mGrounded = false;
		}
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

