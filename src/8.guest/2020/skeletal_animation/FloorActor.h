// ----------------------------------------------------------------
// FloorActor is setup by Carsen Mendoza as a derivative of PlaneActor.
// We wanted to generate a floor that has smooth bumpiness.
// I found PlaneActor lacking in multiple ways, so I decided to make a new actor.
// Instead of generating individual "Plates" I'm just going to generate
// one HUGE plate with bumps.
// 
// On top of what Briggs told me in an email on 2/14, I also need to know how far apart to space the vertices.
// ----------------------------------------------------------------

#pragma once
#include "Actor.h"
#include "vertexArray.h"

class FloorActor : public Actor
{
public:
	FloorActor(class Game* game);
	~FloorActor();
	class BoxComponent* GetBox() { return mBox; }
private:
	class BoxComponent* mBox;
};
