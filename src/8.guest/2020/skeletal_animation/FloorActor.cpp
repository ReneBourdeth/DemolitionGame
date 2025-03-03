// ----------------------------------------------------------------
// FloorActor is setup by Carsen Mendoza as a derivative of PlaneActor.
// We wanted to generate a floor that has smooth bumpiness.
// I found PlaneActor lacking in multiple ways, so I decided to make a new actor.
// Instead of generating individual "Plates" I'm just going to generate
// one HUGE plate with bumps.
// 
// On top of what Briggs told me in an email on 2/14, I also need to know how far apart to space the vertices.
// ----------------------------------------------------------------

#include "FloorActor.h"
#include "Game.h"
#include "Renderer.h"
#include "MeshComponent.h"
#include "BoxComponent.h"
#include "Mesh.h"

FloorActor::FloorActor(Game* game)
	:Actor(game)
{
	SetScale(10.0f);
	MeshComponent* mc = new MeshComponent(this);
	
	//Since we're working with something that would require me to know where each "plate" is, we're just not going to work
	//with individual plates. We won't generate a grid of PlaneActors in Game, we'll generate ONE BIG floorActor!
	Mesh* mesh = GetGame()->GetRenderer()->GetMesh("Assets/Floor.gpmesh");
	mc->SetMesh(mesh);
	// Add collision box
	mBox = new BoxComponent(this);
	mBox->SetObjectBox(mesh->GetBox());

	game->AddFloor(this);
}

FloorActor::~FloorActor()
{
	GetGame()->RemoveFloor(this);
}
