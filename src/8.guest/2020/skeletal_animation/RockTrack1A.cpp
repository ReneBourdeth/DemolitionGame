/*==================================================================================
	//Carsen. I added all of the objects to the game world
	//Caden -- creative designer.
====================================================================================*/

#include <SDL/SDL.h> //for SDL scancodes
#include "RockTrack1A.h"
#include "MoveComponent.h"
#include "AssimpAnimation.h"
#include "BoxComponent.h"
#include "Game.h"
#include "Collision.h"
#include "Renderer.h"

//comment so we can push
RockTrack1A::RockTrack1A(::Game* game)
	: Actor(game)
{ 
	//Spawn in the rocks and stuff!
	decor = new FlatRock(game, 1300, Vector3(15000, -5500, -1000));
	game->addRock(decor);

	decor = new HugeRock(game, 700, Vector3(-12500, -5500, -300));
	game->addRock(decor);

	decor = new FlatRock(game, 1300, Vector3(3000, -24500, -1000));
	game->addRock(decor);

	decor = new FlatRock(game, 1300, Vector3(3000, 15000, -1000));
	game->addRock(decor);

	decor = new Tree(game, 700, Vector3(-16000, 12750, -400));
	game->addRock(decor);

	decor = new Tree(game, 700, Vector3(-18000, -22750, -400));
	game->addRock(decor);

	decor = new Tree(game, 700, Vector3(16000, 12750, -400));
	game->addRock(decor);

	decor = new Tree(game, 700, Vector3(6000, 6750, -400));
	game->addRock(decor);

	decor = new Tree(game, 700, Vector3(4200, -500, -600));
	game->addRock(decor);

	decor = new Tree(game, 700, Vector3(8200, -6500, -600));
	game->addRock(decor);

	decor = new Tree(game, 700, Vector3(15200, -22500, -400));
	game->addRock(decor);

}



void RockTrack1A::UpdateActor(float deltaTime)
{

}

//void TrackActor::ActorInput(const uint8_t* keys)
//{
//	//the world should not handle any actor input
//}


