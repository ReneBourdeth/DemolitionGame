/*==================================================================================
	Track Actor.  Caden

====================================================================================*/

#pragma once

#include <vector>
#include "AssimpActor.h"
#include "FlatRock.h"
#include "Collision.h"

class MoveComponent;

class RockTrack1A : public AssimpActor
{
public:
	RockTrack1A(::Game* game);
	RockTrack1A(const RockTrack1A&) = delete;
	~RockTrack1A() = default;
	//void ActorInput(const uint8_t* keys) override;
	void UpdateActor(float deltaTime) override;


protected:
	//No move component
	//MoveComponent* mMoveComp;
	Actor* sphere;
	Actor* sphere2;
	std::vector<ConvexPolygon> AllDecors;

	FlatRock* decor;
};
