/*==================================================================================
	//Caden
====================================================================================*/

#include <SDL/SDL.h> //for SDL scancodes
#include "FlatRock.h"
#include "MoveComponent.h"
#include "AssimpAnimation.h"
#include "BoxComponent.h"
#include "Game.h"
#include "Collision.h"
#include "Renderer.h"

//comment so we can push
FlatRock::FlatRock(::Game* game, float Scale, Vector3 location)
	: AssimpActor(game, "Assets/World/Rocks/FlatRock.obj", 30000.0, "Assets/World/Rocks/FlatRock.png")
{ 
    SetScale(Scale);
    SetPosition(location);
    // Start from the base points
    for (const Vector2& v : FlatRockVecs)
    {
        Vector2 modified = v * 1300.0f;
        modified.x += location.x;
        modified.y += location.y;
        mRockPoints.push_back(modified);
    }
    RockShape.mVertices = mRockPoints;

    //these two spheres are for debug purposes. I need to draw boxes around all of the rocks and objects we spawn.
    sphere = new Actor(game);
    MeshComponent* mc = new MeshComponent(sphere);
    mc->SetMesh(game->GetRenderer()->GetMesh("Assets/Sphere.gpmesh"));
    sphere->SetScale(20.0f);
}

void FlatRock::UpdateActor(float deltaTime)
{
    static int frame = 0; //For debugging purposes. Draws a shape around the rock to ensure it's its shape.
    static int number = 0;
    if (frame % 10 == 0)
    {
        sphere->SetPosition(Vector3(mRockPoints[number].x, mRockPoints[number].y, 0));
        number++;
        if (number >= mRockPoints.size())
        {
            number = 0;
        }
    }
    frame++;
    /*for (CPUActor* cpu : GetGame()->GetCPUS())
    {
        if (Intersect(RockShape, cpu->getHitBox()->GetObjectBox()))
        {
            cpu->SetPosition(cpu->GetLastPosition());
        }
    }

    if (Intersect(RockShape, GetGame()->GetPlayerCar()->getHitBox()->GetObjectBox()))
    {
        GetGame()->GetPlayerCar()->SetPosition(GetGame()->GetPlayerCar()->GetLastPosition());
    }*/

}


//void TrackActor::ActorInput(const uint8_t* keys)
//{
//	//the world should not handle any actor input
//}


