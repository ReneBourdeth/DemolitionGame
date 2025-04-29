/*==================================================================================
	FlatRock by Carsen Mendoza. I wrote a blender script (python) that'd get the vertices
	for the 2D vector so I could use that along with scale, position
====================================================================================*/

#pragma once

#include <vector>
#include "AssimpActor.h"
#include "Collision.h"
#include "Component.h"

class MoveComponent;

class FlatRock : public AssimpActor
{
public:
	FlatRock(::Game* game, float Scale, Vector3 location);
	FlatRock(const FlatRock&) = delete;
	~FlatRock() = default;
	//void ActorInput(const uint8_t* keys) override;
	void UpdateActor(float deltaTime) override;
	ConvexPolygon GetShape() { return RockShape; }

protected:
	Vector3 mWorldPosition;
	std::vector<Vector2> mRockPoints;
	ConvexPolygon RockShape;

	//for debug purposes
	Actor* sphere;

	const std::vector<Vector2> FlatRockVecs = {
	Vector2(-2.497, 0.895),
	Vector2(1.322, 3.472),
	Vector2(2.057, -2.639),
	Vector2(2.304, 2.716),
	Vector2(-2.027, 1.375),
	Vector2(2.636, -2.168),
	Vector2(2.942, 2.012),
	Vector2(4.025, 0.456),
	Vector2(0.835, -3.408),
	Vector2(-1.786, -3.710),
	Vector2(-2.863, 1.112),
	Vector2(-3.210, -1.937),
	Vector2(-3.307, -0.641),
	Vector2(0.253, 3.721),
	Vector2(-2.270, 2.567),
	Vector2(-2.493, 2.235),
	Vector2(-1.124, 3.344),
	Vector2(-0.564, 3.451)
	};

};
