/*==================================================================================
	Track Actor.  Caden

====================================================================================*/

#pragma once

#include <vector>
#include "AssimpActor.h"

class MoveComponent;

class TrackActorSQUARE : public AssimpActor
{
public:
	TrackActorSQUARE(::Game* game);
	TrackActorSQUARE(const TrackActorSQUARE&) = delete;
	~TrackActorSQUARE() = default;
	//void ActorInput(const uint8_t* keys) override;


protected:
	//No move component
	//MoveComponent* mMoveComp;
};
