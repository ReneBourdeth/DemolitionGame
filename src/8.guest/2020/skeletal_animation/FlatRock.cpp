/*==================================================================================
	//Carsen
====================================================================================*/

#include <SDL/SDL.h> //for SDL scancodes
#include "FlatRock.h"
#include "MoveComponent.h"
#include "AssimpAnimation.h"
#include "BoxComponent.h"
#include "Game.h"
#include "Collision.h"
#include "Renderer.h"

std::vector<Vector2> ComputeConvexHull(std::vector<Vector2> points) //Helper function for creation of rock collision.
{
    //ChatGPT helped me figure this out. I understand the basics of ConvexHulls --- the smallest shape able to be drawn
    //around a given point. However, the logic is sort of lost on me when it says stuff like "Lexicographically"
    //wtf does that mean to a sane person?

    //So yeah. Reading through this, I have a BASIC idea of how it works. Not my work, this function. But it works!
    if (points.size() <= 3)
        return points;

    // Sort points lexicographically (x, then y)
    std::sort(points.begin(), points.end(), [](const Vector2& a, const Vector2& b) {
        return a.x < b.x || (a.x == b.x && a.y < b.y);
        });

    std::vector<Vector2> hull;

    // Lower hull
    for (const Vector2& p : points)
    {
        while (hull.size() >= 2)
        {
            Vector2 a = hull[hull.size() - 2];
            Vector2 b = hull[hull.size() - 1];
            if (Vector2::Cross((b - a), (p - a)) > 0)
                break;
            hull.pop_back();
        }
        hull.push_back(p);
    }

    // Upper hull
    size_t lowerSize = hull.size();
    for (int i = points.size() - 2; i >= 0; --i)
    {
        const Vector2& p = points[i];
        while (hull.size() > lowerSize)
        {
            Vector2 a = hull[hull.size() - 2];
            Vector2 b = hull[hull.size() - 1];
            if (Vector2::Cross((b - a), (p - a)) > 0)
                break;
            hull.pop_back();
        }
        hull.push_back(p);
    }

    hull.pop_back(); // Remove duplicate point
    return hull;
}


//comment so we can push
FlatRock::FlatRock(::Game* game, float Scale, Vector3 location)
	: AssimpActor(game, "Assets/World/Rocks/FlatRock.obj", 30000.0, "Assets/World/Rocks/FlatRock.png")
{ 
    SetScale(Scale);
    SetPosition(location);
    // Start from the base points
    for (const Vector2& v : FlatRockVecs)
    {
        Vector2 modified = v * (1300.0f);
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
    //static int frame = 0; //For debugging purposes. Draws a shape around the rock to ensure it's its shape.
    //static int number = 0;
    //if (frame % 10 == 0)
    //{
    //    sphere->SetPosition(Vector3(mRockPoints[number].x, mRockPoints[number].y, 0));
    //    number++;
    //    if (number >= mRockPoints.size())
    //    {
    //        number = 0;
    //    }
    //}
    //frame++;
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


