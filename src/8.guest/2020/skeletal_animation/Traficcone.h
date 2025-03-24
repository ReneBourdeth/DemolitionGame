#pragma once

#pragma once

#include <vector>
#include "AssimpActor.h"

class MoveComponent;

class Traficcone : public AssimpActor
{
public:
	Traficcone(::Game* game);
	Traficcone(const Traficcone&) = delete;
	~Traficcone() = default;
	void ActorInput(const uint8_t* keys) override;


protected:
	//No move component
	//MoveComponent* mMoveComp;
};
