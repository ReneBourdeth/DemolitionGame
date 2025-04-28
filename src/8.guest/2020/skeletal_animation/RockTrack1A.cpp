/*==================================================================================
	//Caden
====================================================================================*/

#include <SDL/SDL.h> //for SDL scancodes
#include "RockTrack1A.h"
#include "MoveComponent.h"
#include "AssimpAnimation.h"
#include "BoxComponent.h"

//comment so we can push
RockTrack1A::RockTrack1A(::Game* game)
	: AssimpActor(game, "Assets/World/Rocks/CollosalRock.obj", 30000.0, "Assets/World/Rocks/CollosalRock.png")
{
	SetScale(675.0);//new //Caden
	//Quaternion q(Vector3::UnitX, Math::PiOver2); //Stands the model upright
	//SetRotation(q);
	BoxComponent* box = new BoxComponent(this);


	//RockTrack1A will handle the spawning of ALL rocks and the hitboxes for said rocks right here.
	AssimpActor* FlatRock = new AssimpActor(game, "Assets/World/Rocks/FlatRock.obj", 30000, "Assets/World/Rocks/FlatRock.png");
	FlatRock->SetScale(1300.0f);
	FlatRock->SetPosition(Vector3(15000, -5500, -1500));
	box = new BoxComponent(FlatRock);


	FlatRock = new AssimpActor(game, "Assets/World/Rocks/FlatRock.obj", 30000, "Assets/World/Rocks/FlatRock.png");
	FlatRock->SetScale(1300.0f);
	FlatRock->SetPosition(Vector3(-18500, -5500, -1250));

	box = new BoxComponent(FlatRock);

}

//void TrackActor::ActorInput(const uint8_t* keys)
//{
//	//the world should not handle any actor input
//}


