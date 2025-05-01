// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "Component.h"
#include "Math.h"

class MoveComponent : public Component
{
public:
	// Lower update order to update first
	MoveComponent(class Actor* owner, int updateOrder = 10);
	void Update(float deltaTime) override;
	
	//float GetAngularSpeed() const { return mAngularSpeed; }
	float GetForwardSpeed() const { return mForwardSpeed; }
	float GetStrafeSpeed() const { return mStrafeSpeed; } //Carsen Mendoza
	float GetAngularSpeed() const { return mAngularSpeed; }

	//void SetAngularSpeed(float speed) { mAngularSpeed = speed; } we don't use angular speed anymore.
	void SetForwardSpeed(float speed) { mForwardSpeed = speed; } //Carsen Mendoza
	void SetAngularSpeed(float speed) { mAngularSpeed = speed; }
	//This stuff handles the strafing (A + D) movement.
	void SetStrafeSpeed(float speed) { mStrafeSpeed = speed; }   //CARSEN MENDOZA.
	//This stuff handles the camera's movement.
	void AddYawAndPitch(float yawAmount, float pitchAmount); //CARSEN MENDOZA -- For turning the camera! Now it works!

	void SetForwardOverride(const Vector3& dir); //Carsen Mendoza used to smoothly collide with objects.
	void ClearForwardOverride();

	void SetStrafeOverride(const Vector3& dir);
	void ClearStrafeOverride();

protected:
	float mAngularSpeed;
	float mForwardSpeed;
	float mStrafeSpeed; //CARSEN MENDOZA 
	//float mDownSpeed;   //CARSEN MENDOZA -- we want a speed for being able to jump! (Moved. Look at .cpp for details)
	float mYaw;			//CARSEN MENDOZA
	float mPitch;		//CARSEN MENDOZA

private:
	Vector3 mForwardOverride; //Carsen Mendoza --- for smooth collisions.
	bool mUseOverride = false; //How to decide how to use the forward.
	Vector3 mStrafeOverride;       //For overriding strafe direction too
	bool mUseStrafeOverride = false;

};
