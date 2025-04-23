/*==================================================================================
	Track Actor.  Caden

====================================================================================*/

#pragma once

#include <vector>
#include "AssimpActor.h"

class MoveComponent;

class RockTrack5A : public AssimpActor
{
public:
	RockTrack5A(::Game* game);
	RockTrack5A(const RockTrack5A&) = delete;
	~RockTrack5A() = default;
	//void ActorInput(const uint8_t* keys) override;


protected:
	//No move component
	//MoveComponent* mMoveComp;
};
