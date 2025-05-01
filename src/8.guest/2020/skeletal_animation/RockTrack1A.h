/*==================================================================================
	Track Actor.  Caden

====================================================================================*/

#pragma once

#include <vector>
#include "AssimpActor.h"
#include "FlatRock.h"
#include "HugeRock.h"
#include "Tree.h"
#include "Collision.h"

class MoveComponent;
class Rock;

class RockTrack1A : public Actor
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
	std::vector<ConvexPolygon> AllDecors;

	Rock* decor;
};
