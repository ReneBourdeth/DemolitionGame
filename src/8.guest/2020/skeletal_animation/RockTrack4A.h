/*==================================================================================
	Track Actor.  Caden

====================================================================================*/

#pragma once

#include <vector>
#include "AssimpActor.h"

class MoveComponent;

class RockTrack4A : public AssimpActor
{
public:
	RockTrack4A(::Game* game);
	RockTrack4A(const RockTrack4A&) = delete;
	~RockTrack4A() = default;
	//void ActorInput(const uint8_t* keys) override;


protected:
	//No move component
	//MoveComponent* mMoveComp;
};
