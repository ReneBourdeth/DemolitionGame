/*==================================================================================
	Track Actor.  Caden

====================================================================================*/

#pragma once

#include <vector>
#include "AssimpActor.h"

class MoveComponent;

class RockTrack3B : public AssimpActor
{
public:
	RockTrack3B(::Game* game);
	RockTrack3B(const RockTrack3B&) = delete;
	~RockTrack3B() = default;
	//void ActorInput(const uint8_t* keys) override;


protected:
	//No move component
	//MoveComponent* mMoveComp;
};
