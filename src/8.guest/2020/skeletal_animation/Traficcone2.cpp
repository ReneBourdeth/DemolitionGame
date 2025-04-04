/*
================================================
Traffic cone model by AndrijaAlp on turbosquid:
https://www.turbosquid.com/3d-models/mini-road-assets-1125322

implemented by Caden Honea
================================================
*/

#include <SDL/SDL.h> //for SDL scancodes
#include "Traficcone2.h"
#include "MoveComponent.h"
#include "AssimpAnimation.h"

Traficcone2::Traficcone2(::Game* game)
	: AssimpActor(game, "Assets/Track/traffic_cone_lp.fbx", 30000.0, "Assets/Track/traffic_cone_lp_01 - Default_AlbedoTransparency.png")
{
	mGame = game;
	SetScale(5000.0);
	mHitBox = new BoxComponent(this);
	mGame->AddHitBox(mHitBox);
}

void Traficcone2::UpdateActor(float deltaTime)
{
	Actor::UpdateActor(deltaTime);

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
}

void Traficcone2::ActorInput(const uint8_t* keys)
{
	//the world should not handle any actor input
}