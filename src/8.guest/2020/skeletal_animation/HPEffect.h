

//Code by Ben Watson CS360

#pragma once

#include <vector>
#include "Actor.h"
#include "Game.h"
#include <vector>
#include "Mesh.h"
#include "MeshComponent.h"
#include "CPUActor.h"

class MeshComponent;
class Mesh;
class CPUActor;

class HPEffect : public Actor
{
public:
	HPEffect(::Game* game);
	HPEffect(const HPEffect&) = delete;
	~HPEffect() = default;

	void UpdateActor(float deltaTime) override;

	void Display(CPUActor* HPowner);


protected:
	MeshComponent* mc = nullptr;
	std::vector<Mesh*> HPMeshes;
	bool play;
	float frameDelay;
	class CPUActor* owner;
};