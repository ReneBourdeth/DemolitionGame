/*==================================================================================
	EvilGolum came from TurboSquid
	"Stone Golem LowPoly Rigged Animation" By "vladhunter"
	https://www.turbosquid.com/3d-models/rigged-animation-3d-1488804
====================================================================================*/

#pragma once

#include <vector>
#include "AssimpActor.h"

class MoveComponent;

class WorldActor : public AssimpActor
{
public:
	WorldActor(::Game* game);
	WorldActor(const WorldActor&) = delete;
	~WorldActor() = default;
	void ActorInput(const uint8_t* keys) override;


protected:
	//No move component
	//MoveComponent* mMoveComp;
};
