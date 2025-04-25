/*==================================================================================
	Track Actor.  Caden

====================================================================================*/

#pragma once

#include <vector>
#include "AssimpActor.h"

class MoveComponent;

class RockTrack2A : public AssimpActor
{
public:
	RockTrack2A(::Game* game);
	RockTrack2A(const RockTrack2A&) = delete;
	~RockTrack2A() = default;
	//void ActorInput(const uint8_t* keys) override;


protected:
	//No move component
	//MoveComponent* mMoveComp;
};
