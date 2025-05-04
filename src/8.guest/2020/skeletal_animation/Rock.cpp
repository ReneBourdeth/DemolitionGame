/*==================================================================================
	//Carsen
    Model by Quaternius on PolyPizza.com
====================================================================================*/

#include <SDL/SDL.h> //for SDL scancodes
#include "Rock.h"
#include "MoveComponent.h"
#include "AssimpAnimation.h"
#include "BoxComponent.h"
#include "Game.h"
#include "Collision.h"
#include "Renderer.h"

std::vector<Vector2> Rock::ComputeConvexHull(std::vector<Vector2> points) //Helper function for creation of rock collision.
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
Rock::Rock(::Game* game, const char* model, const char* texture)
	: AssimpActor(game, model, 30000.0, texture)
{ 
   
}


void Rock::UpdateActor(float deltaTime)
{

}


//void TrackActor::ActorInput(const uint8_t* keys)
//{
//	//the world should not handle any actor input
//}


