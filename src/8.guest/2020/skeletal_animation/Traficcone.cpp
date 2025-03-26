/*
================================================
Traffic cone model by AndrijaAlp on turbosquid:
https://www.turbosquid.com/3d-models/mini-road-assets-1125322

implemented by Caden Honea
================================================
*/

#include <SDL/SDL.h> //for SDL scancodes
#include "Traficcone.h"
#include "MoveComponent.h"
#include "AssimpAnimation.h"

Traficcone::Traficcone(::Game* game)
	: AssimpActor(game, "Assets/Track/traffic_cone_hp.fbx", 30000.0, "Assets/Track/traffic_cone_lp_01 - Default_AlbedoTransparency.png")
{
	SetScale(100.0);
	
}

void Traficcone::ActorInput(const uint8_t* keys)
{
	//the world should not handle any actor input
}