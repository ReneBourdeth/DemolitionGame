/*==================================================================================
	Track Actor.  Caden

====================================================================================*/

#pragma once

#include <vector>
#include "AssimpActor.h"

class MoveComponent;

class RockTrack4B : public AssimpActor
{
public:
	RockTrack4B(::Game* game);
	RockTrack4B(const RockTrack4B&) = delete;
	~RockTrack4B() = default;
	//void ActorInput(const uint8_t* keys) override;


protected:
	//No move component
	//MoveComponent* mMoveComp;
};
