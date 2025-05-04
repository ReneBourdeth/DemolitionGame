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

class Tree : public Rock
{
public:
	Tree(::Game* game, float Scale, Vector3 location);
	Tree(const Tree&) = delete;
	~Tree() = default;
	//void ActorInput(const uint8_t* keys) override;
	void UpdateActor(float deltaTime) override;
	std::vector<Vector2> GetPoints() const override;

protected:
	//for debug purposes
	Actor* sphere;

	const std::vector<Vector2> FlatRockVecs =
	{
	Vector2(0.2539, -1.2763),
	Vector2(0.1171, -1.1888),
	Vector2(0.0000, -1.0547),
	Vector2(0.3919, -1.2918),
	Vector2(0.5085, -1.2276),
	Vector2(0.6181, -0.9251),
	Vector2(0.5859, -1.0961),
	Vector2(0.6145, -0.7487),
	Vector2(0.5975, -0.5975),
	Vector2(0.6350, -0.4243),
	Vector2(0.5959, -0.4890),
	Vector2(0.7279, -0.3891),
	Vector2(0.8695, -0.3602),
	Vector2(1.1961, -0.2379),
	Vector2(1.0371, -0.3146),
	Vector2(1.3100, -0.1290),
	Vector2(1.3513, 0.0000),
	Vector2(1.1961, 0.2379),
	Vector2(1.3100, 0.1290),
	Vector2(1.0371, 0.3146),
	Vector2(0.8695, 0.3602),
	Vector2(0.6350, 0.4243),
	Vector2(0.7279, 0.3891),
	Vector2(0.5959, 0.4890),
	Vector2(0.5975, 0.5975),
	Vector2(0.6181, 0.9251),
	Vector2(0.6145, 0.7487),
	Vector2(0.5859, 1.0961),
	Vector2(0.5085, 1.2276),
	Vector2(0.2539, 1.2763),
	Vector2(0.3919, 1.2918),
	Vector2(0.1171, 1.1888),
	Vector2(0.0000, 1.0547),
	Vector2(-0.1576, 0.7925),
	Vector2(-0.0897, 0.9104),
	Vector2(-0.2205, 0.7268),
	Vector2(-0.2987, 0.7212),
	Vector2(-0.5538, 0.8288),
	Vector2(-0.4085, 0.7642),
	Vector2(-0.7237, 0.8818),
	Vector2(-0.8941, 0.8941),
	Vector2(-1.1188, 0.7476),
	Vector2(-1.0347, 0.8492),
	Vector2(-1.1324, 0.6053),
	Vector2(-1.0793, 0.4471),
	Vector2(-0.8728, 0.1736),
	Vector2(-0.9814, 0.2977),
	Vector2(-0.7893, 0.0777),
	Vector2(-0.7581, -0.0000),
	Vector2(-0.8728, -0.1736),
	Vector2(-0.7893, -0.0777),
	Vector2(-0.9814, -0.2977),
	Vector2(-1.0793, -0.4471),
	Vector2(-1.1188, -0.7476),
	Vector2(-1.1324, -0.6053),
	Vector2(-1.0347, -0.8492),
	Vector2(-0.8941, -0.8941),
	Vector2(-0.5538, -0.8288),
	Vector2(-0.7237, -0.8818),
	Vector2(-0.4085, -0.7642),
	Vector2(-0.2987, -0.7212),
	Vector2(-0.1576, -0.7925),
	Vector2(-0.2205, -0.7268),
	Vector2(-0.0897, -0.9104)
	};

};
