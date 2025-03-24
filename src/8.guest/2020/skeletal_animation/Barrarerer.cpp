#include <SDL/SDL.h> //for SDL scancodes
#include "Barrarerer.h"
#include "MoveComponent.h"
#include "AssimpAnimation.h"

Barrarerer::Barrarerer(::Game* game)
	: AssimpActor(game, "Assets/Track/road_barrier_hp.fbx", 30000.0, "Assets/Track/road_01 - Default_AlbedoTransparency.png")
{
	SetScale(50.0);
	
}

void Barrarerer::ActorInput(const uint8_t* keys)
{
	//the world should not handle any actor input
}