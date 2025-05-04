/*==================================================================================
	Carsen
    Model by Quaternius on PolyPizza.com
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
	: Rock(game, "Assets/World/Rocks/FlatRock.obj", "Assets/World/Rocks/FlatRock.png")
{ 
    SetScale(Scale);
    SetPosition(location);
    // Start from the base points
    for (const Vector2& v : FlatRockVecs)
    {
        Vector2 modified = v * (Scale+25.0f);
        modified.x += location.x;
        modified.y += location.y;
        mRockPoints.push_back(modified);
    }
    RockShape.mVertices = mRockPoints;

    // Compute convex hull from transformed points
    RockShape.mVertices = ComputeConvexHull(mRockPoints);

    //for each (Vector2 v in mRockPoints)
    //{
    //    //these two spheres are for debug purposes. I need to draw boxes around all of the rocks and objects we spawn.
    //    sphere = new Actor(game);
    //    MeshComponent* mc = new MeshComponent(sphere);
    //    mc->SetMesh(game->GetRenderer()->GetMesh("Assets/Sphere.gpmesh"));
    //    sphere->SetScale(20.0f);
    //    sphere->SetPosition(Vector3(v.x, v.y, 100));
    //}
}


void FlatRock::UpdateActor(float deltaTime)
{

}


std::vector<Vector2> FlatRock::GetPoints() const
{
    return Rock::GetPoints();
}
