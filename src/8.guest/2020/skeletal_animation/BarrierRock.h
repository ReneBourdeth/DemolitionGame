/*==================================================================================
	FlatRock by Carsen Mendoza. I wrote a blender script (python) that'd get the vertices
	for the 2D vector so I could use that along with scale, position
====================================================================================*/

#pragma once

#include <vector>
#include "Rock.h"
#include "Collision.h"
#include "Component.h"

class MoveComponent;

class BarrierRock : public Rock
{
public:
	BarrierRock(::Game* game, float Scale, Vector3 location);
	BarrierRock(const BarrierRock&) = delete;
	~BarrierRock() = default;
	//void ActorInput(const uint8_t* keys) override;
	void UpdateActor(float deltaTime) override;
	std::vector<Vector2> GetPoints() const override;

protected:
	//for debug purposes
	Actor* sphere;

	const std::vector<Vector2> FlatRockVecs =
	{
	Vector2(-0.4938, -0.2183),
	Vector2(-0.4938, 0.2157),
	Vector2(0.5104, 0.2157),
	Vector2(0.5104, -0.2183)
	};

};
