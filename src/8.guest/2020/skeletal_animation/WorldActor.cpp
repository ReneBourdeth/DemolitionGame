/*==================================================================================
	See EvilGolumActor.h for more. - Carsen H. Mendoza
====================================================================================*/

#include <SDL/SDL.h> //for SDL scancodes
#include "WorldActor.h"
#include "MoveComponent.h"
#include "AssimpAnimation.h"

WorldActor::WorldActor(::Game* game)
	: AssimpActor(game, "Assets/World/NewMeshTerrain.fbx", 30000.0, "Assets/texture.png")
{
	SetScale(300.0);
	Quaternion q(Vector3::UnitX, Math::PiOver2); //Stands the model upright
	SetRotation(q);
}


void WorldActor::ActorInput(const uint8_t* keys)
{
	//the world should not handle any actor input
}


