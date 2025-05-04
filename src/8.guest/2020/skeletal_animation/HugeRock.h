/*==================================================================================
	HugeRock Model by Quaternius on PolyPizza.com
	by Carsen Mendoza. I wrote a blender script (python) that'd get the vertices
	for the 2D vector so I could use that along with scale, position
====================================================================================*/

#pragma once

#include <vector>
#include "Rock.h"
#include "Collision.h"
#include "Component.h"

class MoveComponent;

class HugeRock : public Rock
{
public:
	HugeRock(::Game* game, float Scale, Vector3 location);
	HugeRock(const HugeRock&) = delete;
	~HugeRock() = default;
	//void ActorInput(const uint8_t* keys) override;
	void UpdateActor(float deltaTime) override;
	std::vector<Vector2> GetPoints() const override;

protected:
	//for debug purposes
	Actor* sphere;

	const std::vector<Vector2> FlatRockVecs =
	{
	Vector2(-2.9112, 8.6632),
	Vector2(-0.0733, 7.9614),
	Vector2(-7.5391, -6.4064),
	Vector2(-8.5205, -5.6506),
	Vector2(-9.1591, -4.9472),
	Vector2(-10.2419, -3.3910),
	Vector2(-6.4696, -6.6557),
	Vector2(-6.1846, -6.8952),
	Vector2(-5.6523, -6.3858),
	Vector2(-10.7962, -3.0856),
	Vector2(-11.3761, -3.1420),
	Vector2(-12.6834, -2.6089),
	Vector2(-12.9655, -0.6804),
	Vector2(-12.7557, 0.4645),
	Vector2(-10.6998, -3.2938),
	Vector2(2.0873, -5.5334),
	Vector2(-1.1036, -7.9039),
	Vector2(-0.3164, -7.8489),
	Vector2(2.3079, -6.3216),
	Vector2(-2.3944, -8.0141),
	Vector2(-5.5179, -6.7761),
	Vector2(1.7292, -6.4271),
	Vector2(-8.2739, 8.5728),
	Vector2(-8.8523, 8.1020),
	Vector2(-7.0520, 9.3422),
	Vector2(-4.4303, 9.6442),
	Vector2(-11.7839, 5.9475),
	Vector2(-12.3624, 5.4767),
	Vector2(-12.6691, 1.2962),
	Vector2(-13.7520, 2.8525),
	Vector2(-10.5621, 6.7169),
	Vector2(0.6802, 8.6952),
	Vector2(2.7713, 8.4828),
	Vector2(8.4734, 6.7396),
	Vector2(7.7065, 7.6412),
	Vector2(3.5268, 9.4506),
	Vector2(3.0475, -5.4456),
	Vector2(3.7791, -5.5906),
	Vector2(7.1937, -3.1593),
	Vector2(6.6864, -4.9861),
	Vector2(18.2583, 3.4175),
	Vector2(10.6412, -4.6107),
	Vector2(18.3379, 1.1916),
	Vector2(11.9567, -4.8714),
	Vector2(18.0967, -0.4996),
	Vector2(17.1844, -3.7845),
	Vector2(8.1741, -3.8018),
	Vector2(10.1896, 6.5048),
	Vector2(17.3764, 5.1843),
	Vector2(12.8846, 7.3535),
	Vector2(17.3810, 5.8537),
	Vector2(12.1695, 7.2815),
	Vector2(11.9785, 6.6230),
	Vector2(15.2748, 6.6593),
	Vector2(16.0650, 6.0062)
	};

};
