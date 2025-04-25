/*==================================================================================
	Track Actor.  Caden

====================================================================================*/

#pragma once

#include <vector>
#include "AssimpActor.h"

class MoveComponent;

class RockTrack5B : public AssimpActor
{
public:
	RockTrack5B(::Game* game);
	RockTrack5B(const RockTrack5B&) = delete;
	~RockTrack5B() = default;
	//void ActorInput(const uint8_t* keys) override;


protected:
	//No move component
	//MoveComponent* mMoveComp;
};
