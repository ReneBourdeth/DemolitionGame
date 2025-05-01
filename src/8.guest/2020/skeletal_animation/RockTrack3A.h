/*==================================================================================
	Track Actor.  Caden

====================================================================================*/

#pragma once

#include <vector>
#include "AssimpActor.h"
#include "HugeRock.h"
#include "FlatRock.h"
#include "Tree.h"
#include "BarrierRock.h"

class MoveComponent;
class Rock;

class RockTrack3A : public AssimpActor
{
public:
	RockTrack3A(::Game* game);
	RockTrack3A(const RockTrack3A&) = delete;
	~RockTrack3A() = default;
	//void ActorInput(const uint8_t* keys) override;


protected:
	//No move component
	//MoveComponent* mMoveComp;
	std::vector<ConvexPolygon> AllDecors;
	Rock* decor;
};
