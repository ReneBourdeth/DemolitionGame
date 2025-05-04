/*==================================================================================
	//Caden. We removed this from the game, tho :( Only 3 maps
====================================================================================*/

#include <SDL/SDL.h> //for SDL scancodes
#include "RockTrack4A.h"
#include "MoveComponent.h"
#include "AssimpAnimation.h"

//comment so we can push
RockTrack4A::RockTrack4A(::Game* game)
	: AssimpActor(game, "Assets/Track/RockTrack4A.obj", 30000.0, "Assets/Track/TrackTexture.png")
{
	SetScale(350.0);//new //Caden
	Quaternion q(Vector3::UnitX, Math::PiOver2); //Stands the model upright
	SetRotation(q);
}

//void TrackActor::ActorInput(const uint8_t* keys)
//{
//	//the world should not handle any actor input
//}


