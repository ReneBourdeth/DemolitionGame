/*==================================================================================
	//Carsen. I added all of the objects to the game world
	//Caden -- Creative designer
====================================================================================*/

#include <SDL/SDL.h> //for SDL scancodes
#include "RockTrack2A.h"
#include "MoveComponent.h"
#include "AssimpAnimation.h"
#include "Game.h"

//comment so we can push
RockTrack2A::RockTrack2A(::Game* game)
	: AssimpActor(game, "Assets/Track/RockTrack2A.obj", 30000.0, "Assets/Track/TrackTexture.png")
{
	SetScale(0.0f);
	decor = new FlatRock(game, 1000, Vector3(4000, -5500, -800));
	game->addRock(decor);

	decor = new FlatRock(game, 1500, Vector3(-21500, -6500, -800));
	game->addRock(decor);

	decor = new Tree(game, 350, Vector3(2000, 6000, -400));
	game->addRock(decor);

	decor = new Tree(game, 360, Vector3(8000, -6000, -400));
	game->addRock(decor);

	decor = new Tree(game, 400, Vector3(-17000, 8000, -600));
	game->addRock(decor);

	decor = new HugeRock(game, 700, Vector3(-1500, -22500, -800));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(10000, 16000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(9000, 16000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(8000, 16000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(7000, 16000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(6000, 16000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(5000, 16000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(4000, 16000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(3000, 16000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(2000, 16000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(1000, 16000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(00, 16000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-1000, 16000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-2000, 16000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-3000, 16000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-4000, 16000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-5000, 16000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-6000, 16000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-7000, 16000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-8000, 16000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-9000, 16000, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-10000, 16000, -300));
	game->addRock(decor);

	//===================================================================
	decor = new BarrierRock(game, 1000, Vector3(10000, 3500, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(9000, 3500, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(8000, 3500, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(7000, 3500, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(6000, 3500, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(5000, 3500, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(4000, 3500, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(3000, 3500, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(2000, 3500, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(1000, 3500, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(00, 3500, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-1000, 3500, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-2000, 3500, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-3000, 3500, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-4000, 3500, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-5000, 3500, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-6000, 3500, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-7000, 3500, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-8000, 3500, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-9000, 3500, -300));
	game->addRock(decor);

	decor = new BarrierRock(game, 1000, Vector3(-10000, 3500, -300));
	game->addRock(decor);

}


//void TrackActor::ActorInput(const uint8_t* keys)
//{
//	//the world should not handle any actor input
//}


