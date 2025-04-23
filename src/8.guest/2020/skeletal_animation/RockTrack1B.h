/*==================================================================================
	Track Actor.  Caden

====================================================================================*/

#pragma once

#include <vector>
#include "AssimpActor.h"

class MoveComponent;

class RockTrack1B : public AssimpActor
{
public:
	RockTrack1B(::Game* game);
	RockTrack1B(const RockTrack1B&) = delete;
	~RockTrack1B() = default;
	//void ActorInput(const uint8_t* keys) override;


protected:
	//No move component
	//MoveComponent* mMoveComp;
};
