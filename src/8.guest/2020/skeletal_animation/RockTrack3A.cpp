/*==================================================================================
	//Carsen. I added all of the objects to the game world
	//Caden was the creative director
====================================================================================*/

#include <SDL/SDL.h> //for SDL scancodes
#include "RockTrack3A.h"
#include "MoveComponent.h"
#include "AssimpAnimation.h"
#include "Game.h"

//comment so we can push
RockTrack3A::RockTrack3A(::Game* game)
	: AssimpActor(game, "Assets/Track/RockTrack3A.obj", 30000.0, "Assets/Track/TrackTexture.png")
{
	SetScale(0.0);

	//===================================================================
	decor = new BarrierRock(game, 1000, Vector3(10000, 14000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(9000, 14000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(8000, 14000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(7000, 14000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(6000, 14000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(5000, 14000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(4000, 14000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(3000, 14000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(2000, 14000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(1000, 14000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(00, 14000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-1000, 14000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-2000, 14000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-3000, 14000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-4000, 14000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-5000, 14000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-6000, 14000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-7000, 14000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-8000, 14000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-9000, 14000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-10000, 14000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-11000, 14000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-12000, 14000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-13000, 14000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-14000, 14000, -300));
	game->addRock(decor);

	//===================================================================
	decor = new BarrierRock(game, 1000, Vector3(10000, -23000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(9000, -23000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(8000, -23000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(7000, -23000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(6000, -23000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(5000, -23000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(4000, -23000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(3000, -23000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(2000, -23000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(1000, -23000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(00, -23000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-1000, -23000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-2000, -23000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-3000, -23000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-4000, -23000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-5000, -23000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-6000, -23000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-7000, -23000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-8000, -23000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-9000, -23000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-10000, -23000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-11000, -23000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-12000, -23000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-13000, -23000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-14000, -23000, -300));
	game->addRock(decor);

	decor = new FlatRock(game, 3400, Vector3(-3000, -5000, -2000));
	game->addRock(decor);

	decor = new Tree(game, 400, Vector3(10000, 18000, -200));
	game->addRock(decor);

	decor = new Tree(game, 400, Vector3(5000, -27000, -200));
	game->addRock(decor);

	decor = new Tree(game, 400, Vector3(-22000, 0, -200));
	game->addRock(decor);
}

//void TrackActor::ActorInput(const uint8_t* keys)
//{
//	//the world should not handle any actor input
//}


