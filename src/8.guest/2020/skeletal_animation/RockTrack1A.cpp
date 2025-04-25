/*==================================================================================
	//Caden
====================================================================================*/

#include <SDL/SDL.h> //for SDL scancodes
#include "RockTrack1A.h"
#include "MoveComponent.h"
#include "AssimpAnimation.h"

//comment so we can push
RockTrack1A::RockTrack1A(::Game* game)
	: AssimpActor(game, "Assets/Track/RockTrack1A.obj", 30000.0, "Assets/Track/TrackTexture.png")
{
	SetScale(350.0);//new //Caden
	Quaternion q(Vector3::UnitX, Math::PiOver2); //Stands the model upright
	SetRotation(q);
}

//void TrackActor::ActorInput(const uint8_t* keys)
//{
//	//the world should not handle any actor input
//}


