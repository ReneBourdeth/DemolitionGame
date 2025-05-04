/*
================================================
This class is made to allow vertical ascension and descension along a ramp.
================================================
*/

#pragma once

#pragma once

#include <vector>
#include "AssimpActor.h"
#include "BoxComponent.h" //We need a hitbox for this thang.

class MoveComponent;

class RampActor : public AssimpActor
{
public:
	RampActor(::Game* game);
	RampActor(const RampActor&) = delete;
	~RampActor() = default;

	void UpdateActor(float deltaTime) override;


protected:
	
};
