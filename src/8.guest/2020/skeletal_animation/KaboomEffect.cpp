
#pragma once

#include "KaboomEffect.h"
#include "Renderer.h"
#include <cstdlib>
#include <ctime>

KaboomEffect::KaboomEffect(Game* game) : Actor(game)
{
	//Added audio components
	mAudioComp = new AudioComponent(this); //Rene

	explosionSounds.push_back("event:/HurtinMorning1");
	explosionSounds.push_back("event:/HurtinMorning2");
	explosionSounds.push_back("event:/NeutronStyle");
	explosionSounds.push_back("event:/OMGKill_jk");
	explosionSounds.push_back("event:/aahh1");
	explosionSounds.push_back("event:/aahh2");
	explosionSounds.push_back("event:/aahh3");

	static bool seeded = false;
	if (!seeded)
	{
		std::srand(static_cast<unsigned int>(std::time(nullptr)));
		seeded = true;
	}

	kaboomMeshes.push_back(GetGame()->GetRenderer()->GetMesh("Assets/Effects/Explosion/kaboom2.gpmesh"));
	kaboomMeshes.push_back(GetGame()->GetRenderer()->GetMesh("Assets/Effects/Explosion/kaboom3.gpmesh"));
	kaboomMeshes.push_back(GetGame()->GetRenderer()->GetMesh("Assets/Effects/Explosion/kaboom4.gpmesh"));
	kaboomMeshes.push_back(GetGame()->GetRenderer()->GetMesh("Assets/Effects/Explosion/kaboom5.gpmesh"));
	kaboomMeshes.push_back(GetGame()->GetRenderer()->GetMesh("Assets/Effects/Explosion/kaboom6.gpmesh"));
	kaboomMeshes.push_back(GetGame()->GetRenderer()->GetMesh("Assets/Effects/Explosion/kaboom7.gpmesh"));
	kaboomMeshes.push_back(GetGame()->GetRenderer()->GetMesh("Assets/Effects/Explosion/kaboom8.gpmesh"));
	kaboomMeshes.push_back(GetGame()->GetRenderer()->GetMesh("Assets/Effects/Explosion/kaboom9.gpmesh"));
	kaboomMeshes.push_back(GetGame()->GetRenderer()->GetMesh("Assets/Effects/Explosion/kaboom10.gpmesh"));
	kaboomMeshes.push_back(GetGame()->GetRenderer()->GetMesh("Assets/Effects/Explosion/kaboom11.gpmesh"));
	kaboomMeshes.push_back(GetGame()->GetRenderer()->GetMesh("Assets/Effects/Explosion/kaboom12.gpmesh"));
	kaboomMeshes.push_back(GetGame()->GetRenderer()->GetMesh("Assets/Effects/Explosion/kaboom13.gpmesh"));
	kaboomMeshes.push_back(GetGame()->GetRenderer()->GetMesh("Assets/Effects/Explosion/kaboom14.gpmesh"));
	kaboomMeshes.push_back(GetGame()->GetRenderer()->GetMesh("Assets/Effects/Explosion/kaboom15.gpmesh"));
	kaboomMeshes.push_back(GetGame()->GetRenderer()->GetMesh("Assets/Effects/Explosion/kaboom16.gpmesh"));
	kaboomMeshes.push_back(nullptr);

	mc = new MeshComponent(this);
	mc->SetUsesLighting(false);
	mc->SetTextureIndex(1);
	SetScale(0.0f);
}


void KaboomEffect::UpdateActor(float deltaTime)
{
	if (play)
	{
		Quaternion rotation = Quaternion::Concatenate(
			Quaternion::Concatenate(
				Quaternion(-1 * (Vector3::UnitX), Math::PiOver2),
				Quaternion(Vector3::UnitZ, Math::Pi * 0.5f)),
			GetGame()->GetPlayerCar()->GetRotation()
		);
		SetRotation(rotation);

		frameDelay -= deltaTime;

		if (frameDelay <= 0.0f)
		{
			Mesh* currentMesh = kaboomMeshes.front();

			kaboomMeshes.push_back(currentMesh);
			kaboomMeshes.pop_front();

			if (currentMesh != nullptr)
			{
				mc->SetMesh(currentMesh);
				frameDelay = 0.05f;
			}
			else
			{
				play = false;
				SetScale(0.0f);
			}
		}
	}
}

void KaboomEffect::Kaboom()
{
	mAudioComp->PlayEvent("event:/Explosion");

	//Play a random sound
	int randomIndex = std::rand() % explosionSounds.size();
	mAudioComp->PlayEvent(explosionSounds[randomIndex]);

	SetScale(20.0f);
	play = true; 
}