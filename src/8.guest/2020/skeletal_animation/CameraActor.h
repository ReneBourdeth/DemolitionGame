// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "Actor.h"

class CameraActor : public Actor
{
public:
	CameraActor(class Game* game);

	void UpdateActor(float deltaTime) override;
	void ActorInput(const uint8_t* keys) override;
private:
	class MoveComponent* mMoveComp;
	float mDownSpeed; //Carsen Mendoza -- For gravity.
	float mUpSpeed;  //Carsen Mendoza -- For jumping.
	bool mGrounded; //Testing shows we need a flag to make sure the player is on the ground
				   //otherwise, infinite jumps! -- Carsen Mendoza
};
