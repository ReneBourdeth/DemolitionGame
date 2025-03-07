/*==================================================================================
	See EvilGolumActor.h for more. - Carsen H. Mendoza
====================================================================================*/

#include <SDL/SDL.h> //for SDL scancodes
#include "WorldActor.h"
#include "MoveComponent.h"
#include "AssimpAnimation.h"

WorldActor::WorldActor(::Game* game)
	: AssimpActor(game, "Assets/NewMeshTerrain.fbx", 30000.0, "Assets/texture.png")
{
	SetScale(10.0);//
}


void WorldActor::ActorInput(const uint8_t* keys)
{
	//the world should not handle any actor input
}


