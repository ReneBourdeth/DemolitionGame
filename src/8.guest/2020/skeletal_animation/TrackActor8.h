/*==================================================================================
	Track Actor.  Caden

====================================================================================*/

#pragma once

#include <vector>
#include "AssimpActor.h"

class MoveComponent;

class TrackActor8 : public AssimpActor
{
public:
	TrackActor8(::Game* game);
	TrackActor8(const TrackActor8&) = delete;
	~TrackActor8() = default;
	//void ActorInput(const uint8_t* keys) override;


protected:
	//No move component
	//MoveComponent* mMoveComp;
};
