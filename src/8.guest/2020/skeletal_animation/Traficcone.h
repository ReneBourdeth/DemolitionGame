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

class MoveComponent;

class Traficcone : public AssimpActor
{
public:
	Traficcone(::Game* game);
	Traficcone(const Traficcone&) = delete;
	~Traficcone() = default;
	void ActorInput(const uint8_t* keys) override;


protected:
	//No move component
	//MoveComponent* mMoveComp;
};
