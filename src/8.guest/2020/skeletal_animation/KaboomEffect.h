

//Code by Ben Watson CS360

#pragma once

#include <vector>
#include "Actor.h"
#include "Game.h"
#include <list>
#include "Mesh.h"
#include "MeshComponent.h"
#include "CarActor.h"
#include "SoundEvent.h"

class MeshComponent;
class Mesh;

class KaboomEffect : public Actor
{
public:
	KaboomEffect(::Game* game);
	KaboomEffect(const KaboomEffect&) = delete;
	~KaboomEffect() = default;

	void UpdateActor(float deltaTime) override;

	void Kaboom();


protected:
	MeshComponent* mc = nullptr;
	std::list<Mesh*> kaboomMeshes;
	bool play;
	float frameDelay;
	class AudioComponent* mAudioComp;
};