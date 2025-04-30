/*==================================================================================
	//Caden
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
	: AssimpActor(game, "Assets/World/Rocks/CollosalRock.obj", 30000.0, "Assets/World/Rocks/CollosalRock.png")
{ 
	decor = new FlatRock(game, 1300, Vector3(15000, -5500, -1000));
	game->addFlatRock(decor);


	decor = new FlatRock(game, 1300, Vector3(-10000, -5500, -1000));
	game->addFlatRock(decor);

}



void RockTrack1A::UpdateActor(float deltaTime)
{

}

//void TrackActor::ActorInput(const uint8_t* keys)
//{
//	//the world should not handle any actor input
//}


