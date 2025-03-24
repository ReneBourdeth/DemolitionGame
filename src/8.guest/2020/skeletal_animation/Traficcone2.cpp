#include <SDL/SDL.h> //for SDL scancodes
#include "Traficcone2.h"
#include "MoveComponent.h"
#include "AssimpAnimation.h"

Traficcone2::Traficcone2(::Game* game)
	: AssimpActor(game, "Assets/Track/traffic_cone_lp.fbx", 30000.0, "Assets/Track/traffic_cone_lp_01 - Default_AlbedoTransparency.png")
{
	SetScale(5000.0);
	
}

void Traficcone2::ActorInput(const uint8_t* keys)
{
	//the world should not handle any actor input
}