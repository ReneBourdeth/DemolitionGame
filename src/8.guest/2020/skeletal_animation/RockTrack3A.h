/*==================================================================================
	Track Actor.  Caden

====================================================================================*/

#pragma once

#include <vector>
#include "AssimpActor.h"

class MoveComponent;

class RockTrack3A : public AssimpActor
{
public:
	RockTrack3A(::Game* game);
	RockTrack3A(const RockTrack3A&) = delete;
	~RockTrack3A() = default;
	//void ActorInput(const uint8_t* keys) override;


protected:
	//No move component
	//MoveComponent* mMoveComp;
};
