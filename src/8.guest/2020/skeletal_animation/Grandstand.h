/*==================================================================================
	Track Actor.  Caden

====================================================================================*/

#pragma once

#include <vector>
#include "AssimpActor.h"

class MoveComponent;

class Grandstand : public AssimpActor
{
public:
	Grandstand(::Game* game);
	Grandstand(const Grandstand&) = delete;
	~Grandstand() = default;
	//void ActorInput(const uint8_t* keys) override;


protected:
	//No move component
	//MoveComponent* mMoveComp;
};
