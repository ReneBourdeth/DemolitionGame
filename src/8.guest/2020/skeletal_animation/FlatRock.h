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

	const std::vector<Vector2> FlatRockVecs =
	{
	Vector2(-2.4970, 0.8953),
	Vector2(1.3224, 3.4716),
	Vector2(2.0572, -2.6389),
	Vector2(2.3038, 2.7158),
	Vector2(-2.0270, 1.3755),
	Vector2(2.6357, -2.1681),
	Vector2(2.9424, 2.0124),
	Vector2(4.0252, 0.4561),
	Vector2(0.8354, -3.4083),
	Vector2(-1.7864, -3.7103),
	Vector2(-3.2101, -1.9373),
	Vector2(-3.3072, -0.6407),
	Vector2(0.2529, 3.7209),
	Vector2(-2.2698, 2.5672),
	Vector2(-0.0321, 3.9603),
	Vector2(-1.4848, 3.3672),
	Vector2(-0.9453, 3.7171),
	Vector2(2.3464, -2.4035),
	Vector2(3.4838, 1.2342),
	Vector2(1.4463, -3.0236),
	Vector2(-0.4755, -3.5593),
	Vector2(-2.4982, -2.8238),
	Vector2(2.6231, 2.3641),
	Vector2(3.3305, -0.8560),
	Vector2(1.8131, 3.0937),
	Vector2(-2.9021, 0.1273),
	Vector2(-3.2586, -1.2890),
	Vector2(-0.4887, 3.8387),
	Vector2(-1.6971, 2.9558)
	};

};
