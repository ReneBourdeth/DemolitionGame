/*==================================================================================
	Track Actor.  Caden

====================================================================================*/

#pragma once

#include <vector>
#include "AssimpActor.h"

class MoveComponent;

class RockTrack2B : public AssimpActor
{
public:
	RockTrack2B(::Game* game);
	RockTrack2B(const RockTrack2B&) = delete;
	~RockTrack2B() = default;
	//void ActorInput(const uint8_t* keys) override;


protected:
	//No move component
	//MoveComponent* mMoveComp;
};
