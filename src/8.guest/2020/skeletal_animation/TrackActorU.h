/*==================================================================================
	Track Actor.  Caden

====================================================================================*/

#pragma once

#include <vector>
#include "AssimpActor.h"

class MoveComponent;

class TrackActorU : public AssimpActor
{
public:
	TrackActorU(::Game* game);
	TrackActorU(const TrackActorU&) = delete;
	~TrackActorU() = default;
	//void ActorInput(const uint8_t* keys) override;


protected:
	//No move component
	//MoveComponent* mMoveComp;
};
