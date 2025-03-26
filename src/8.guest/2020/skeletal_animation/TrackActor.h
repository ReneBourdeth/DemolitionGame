/*==================================================================================
	Track Actor. Carsen Mendoza & Caden
	needs to be separated in blender so we can build a functioning track
====================================================================================*/

#pragma once

#include <vector>
#include "AssimpActor.h"

class MoveComponent;

class TrackActor : public AssimpActor
{
public:
	TrackActor(::Game* game);
	TrackActor(const TrackActor&) = delete;
	~TrackActor() = default;
	//void ActorInput(const uint8_t* keys) override;


protected:
	//No move component
	//MoveComponent* mMoveComp;
};
