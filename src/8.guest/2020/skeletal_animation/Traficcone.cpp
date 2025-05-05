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
	mGame = game;
	SetScale(50.0);
	mHitBox = new BoxComponent(this);
}

void Traficcone::UpdateActor(float deltaTime)
{
	Actor::UpdateActor(deltaTime);

	if (hat && firsttime == 1)
	{
		firsttime++;
		GetGame()->GetPlayerCar()->AddCones();
		heightOfCone = GetGame()->GetPlayerCar()->GetCones();
		return;
	}
	if (hat)
	{
		SetPosition(GetGame()->GetPlayerCar()->GetPosition() +
			Vector3(0, 0, 250 * heightOfCone));
	}

	//============== Collision stuff --- Carsen Mendoza ===========================\\
	// Create and update the AABB for the FPSActor (camera) -- Carsen Mendoza
	float actorWidth = 1500.0f;
	float actorHeight = 1500.0f;
	float actorDepth = 1500.0f;
	// Get the current position of the FPSActor
	Vector3 actorPosition = GetPosition();
	// Calculate the min and max points for the AABB based on the actor's position
	Vector3 min = actorPosition - Vector3(actorWidth / 2, actorHeight / 2, actorDepth / 2);
	Vector3 max = actorPosition + Vector3(actorWidth / 2, actorHeight / 2, actorDepth / 2);

	// Update the AABB -- Carsen Mendoza
	AABB actorBox(min, max);
	mHitBox->SetObjectBox(actorBox);

	if (Intersect(mHitBox->GetObjectBox(), GetGame()->GetPlayerCar()->getHitBox()->GetObjectBox()))
	{
		hat = true;
	}

}

void Traficcone::ActorInput(const uint8_t* keys)
{
	//the world should not handle any actor input
}


void Traficcone::collisionDetect()
{
    //============== Collision stuff --- Carsen & Mya ===========================\\
    // Create and update the AABB for the FPSActor (camera) -- Carsen Mendoza
    // Get current actor center position
    Vector3 actorPosition = GetPosition();
    Vector3 sizeOfBox = Vector3(250, 250, 300);
    // Calculate AABB min/max based on center and extents
    Vector3 min = actorPosition - sizeOfBox;
    Vector3 max = actorPosition + sizeOfBox;

    // Create and set AABB
    AABB actorBox(min, max);
    mHitBox->SetObjectBox(actorBox);

	if (Intersect(mHitBox->GetObjectBox(), GetGame()->GetPlayerCar()->getHitBox()->GetObjectBox()))
	{
		//If the traffic cone gets hit by the player, send it!
	}

    for each (CPUActor * cpu in mGame->GetCPUS())
    {
        if (Intersect(mHitBox->GetObjectBox(), cpu->getHitBox()->GetObjectBox()))
        {
            //If an NPC hits it, don't do too much. Just send it slightly in the same direction.
        }
    }

}