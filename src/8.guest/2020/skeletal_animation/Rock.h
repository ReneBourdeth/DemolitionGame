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

class Rock : public AssimpActor
{
public:
	Rock(::Game* game, const char* model, const char* texture = nullptr);
	Rock(const Rock&) = delete;
	~Rock() = default;
	//void ActorInput(const uint8_t* keys) override;
	void UpdateActor(float deltaTime) override;
	ConvexPolygon GetShape() { return RockShape; }
	std::vector<Vector2> ComputeConvexHull(std::vector<Vector2> points);

	virtual std::vector<Vector2> GetPoints() const { return mRockPoints; }

protected:
	Vector3 mWorldPosition;
	std::vector<Vector2> mRockPoints;
	ConvexPolygon RockShape;

	//for debug purposes
	Actor* sphere;

};
