/*
================================================
Traffic cone model by AndrijaAlp on turbosquid:
https://www.turbosquid.com/3d-models/mini-road-assets-1125322

implemented by Caden Honea
================================================
*/

#pragma once

#pragma once

#include <vector>
#include "AssimpActor.h"
#include "BoxComponent.h"
#include "Game.h"

class MoveComponent;

class Traficcone2 : public AssimpActor
{
public:
	Traficcone2(::Game* game);
	Traficcone2(const Traficcone2&) = delete;
	~Traficcone2() = default;
	void ActorInput(const uint8_t* keys) override;
	void UpdateActor(float deltaTime) override;


protected:
	//No move component
	//MoveComponent* mMoveComp;
	BoxComponent* mHitBox;
	Game* mGame;
};
