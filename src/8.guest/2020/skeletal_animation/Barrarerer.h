/*
================================================
Barrier model by AndrijaAlp on turbosquid:
https://www.turbosquid.com/3d-models/mini-road-assets-1125322

implemented by Caden Honea
================================================
*/

#pragma once

#pragma once

#include <vector>
#include "AssimpActor.h"

class MoveComponent;

class Barrarerer : public AssimpActor
{
public:
	Barrarerer(::Game* game);
	Barrarerer(const Barrarerer&) = delete;
	~Barrarerer() = default;
	void ActorInput(const uint8_t* keys) override;


protected:
	//No move component
	//MoveComponent* mMoveComp;
};
