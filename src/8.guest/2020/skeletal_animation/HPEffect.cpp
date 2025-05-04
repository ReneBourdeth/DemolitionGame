/*
	HPEffect is derivative of KaboomEffect.h written by BenWatson.
	This class is written by Carsen Mendoza with assets made by Mya Carey.
	CS365 - 4/11/2025
*/


#pragma once

#include "HPEffect.h"
#include "Renderer.h"

HPEffect::HPEffect(Game* game) : Actor(game)
{
	HPMeshes.push_back(GetGame()->GetRenderer()->GetMesh("Assets/Effects/CPUHP/HP0.gpmesh"));
	HPMeshes.push_back(GetGame()->GetRenderer()->GetMesh("Assets/Effects/CPUHP/HP1.gpmesh"));
	HPMeshes.push_back(GetGame()->GetRenderer()->GetMesh("Assets/Effects/CPUHP/HP2.gpmesh"));
	HPMeshes.push_back(GetGame()->GetRenderer()->GetMesh("Assets/Effects/CPUHP/HP3.gpmesh"));
	HPMeshes.push_back(GetGame()->GetRenderer()->GetMesh("Assets/Effects/CPUHP/HP4.gpmesh"));
	HPMeshes.push_back(GetGame()->GetRenderer()->GetMesh("Assets/Effects/CPUHP/HP5.gpmesh"));
	HPMeshes.push_back(nullptr);

	mc = new MeshComponent(this);
	mc->SetUsesLighting(false);
	mc->SetTextureIndex(1);
	SetScale(0.0f);
}


void HPEffect::UpdateActor(float deltaTime)
{
	if (owner)
	{
		// Match camera rotation so it always faces the player
		Quaternion rotation = Quaternion::Concatenate(
			Quaternion::Concatenate(
				Quaternion(-1 * (Vector3::UnitX), Math::PiOver2),
				Quaternion(Vector3::UnitZ, Math::Pi * 0.5f)),
			GetGame()->GetPlayerCar()->GetRotation()
		);
		SetRotation(rotation);

		int HP = owner->getHp();

		// Map HP to mesh index
		int index = 0;
		if (HP <= 0)
		{
			SetScale(0.0f);
			mc->SetMesh(nullptr);
			play = false;
		}
		else
		{
			if (HP > 320) index = 5;
			else if (HP > 240) index = 4;
			else if (HP > 160) index = 3;
			else if (HP > 80) index = 2;
			else if (HP > 0) index = 1;
			else index = 0;

			// Safety check in case something goes wrong
			if (HPMeshes[index])
			{
				mc->SetMesh(HPMeshes[index]);
			}
		}
		// Follow owner position
		Vector3 pos = owner->GetPosition() + Vector3(0, 0, 900); // Adjust offset as needed
		SetPosition(pos);
	}
}

void HPEffect::Display(CPUActor* HPowner)
{
	owner = HPowner;
	SetScale(10.0f);
}