// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "Actor.h"
#include "Collision.h" //this is so we can give the camera a hitbox and a collision-capsule!

class CameraActor : public Actor
{
public:
	CameraActor(class Game* game);

	void UpdateActor(float deltaTime) override;
	void ActorInput(const uint8_t* keys) override;

private:
	class MoveComponent* mMoveComp;
	float mUPnDOWNSpeed; //Carsen Mendoza -- For gravity AND jumping.
	bool mGrounded; //Testing shows we need a flag to make sure the player is on the ground
	//otherwise, infinite jumps! -- Carsen Mendoza


};
