#pragma once

#pragma once

#include <vector>
#include "AssimpActor.h"

class MoveComponent;

class Traficcone2 : public AssimpActor
{
public:
	Traficcone2(::Game* game);
	Traficcone2(const Traficcone2&) = delete;
	~Traficcone2() = default;
	void ActorInput(const uint8_t* keys) override;


protected:
	//No move component
	//MoveComponent* mMoveComp;
};
