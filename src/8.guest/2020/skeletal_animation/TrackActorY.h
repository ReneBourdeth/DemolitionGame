/*==================================================================================
	Track Actor.  Caden

====================================================================================*/

#pragma once

#include <vector>
#include "AssimpActor.h"

class MoveComponent;

class TrackActorY : public AssimpActor
{
public:
	TrackActorY(::Game* game);
	TrackActorY(const TrackActorY&) = delete;
	~TrackActorY() = default;
	//void ActorInput(const uint8_t* keys) override;


protected:
	//No move component
	//MoveComponent* mMoveComp;
};
