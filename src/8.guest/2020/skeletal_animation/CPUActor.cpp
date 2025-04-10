/*
================================================
Implementation of CPUActor
Implemented by Anand-Ochir Amartuvshin & Carson Smtih
================================================
*/
#include "CPUActor.h"
#include "MoveComponent.h"
#include "Game.h"
#include "Math.h"
#include <cstdlib>
#include <iostream>

// Anand & Carson
CPUActor::CPUActor(Game* game)
    : AssimpActor(game, "Assets/MonsterTruck.fbx", 30000.0, "Assets/RacingCar.png"),
    mTargetPosition(Vector3::Zero),
    mDecisionTimer(0.0f),
    mMaxDecisionTime(1.5f),
    mHasTarget(false)
{
    SetScale(70.0f);
    mMoveComp = new MoveComponent(this);
    mHitBox = new BoxComponent(this);
    mHitBox->SetShouldRotate(true);
    HP = 500;
    game->addCPU(this);
}

void CPUActor::applyImpact(float impactSpeed) //Mya & Carsen
{
    int damage = int(impactSpeed * 0.25f);
    HP -= damage * 0.05; //further decrease the damage.
                        //if speed = 2000, 25% = 500. 5% of 500 = 25

    //Stun the car for a short period
    stunned = true;
    stunTimer = 1.5f; //stun duration in seconds

    //Apply knockback even if stunned
    mCurrentSpeed -= 0.25*impactSpeed;
    mMoveComp->SetForwardSpeed(mCurrentSpeed);
}

// Anand & Carson
void CPUActor::UpdateActor(float deltaTime)
{
    AssimpActor::UpdateActor(deltaTime);

    // Update decision timer and decide new target if needed
    mDecisionTimer += deltaTime;
    if (mDecisionTimer >= mMaxDecisionTime || !mHasTarget)
    {
        DecideNewTarget();
        mDecisionTimer = 0.0f; // Reset timer after decision
    }

    if (stunned)
    {
        stunTimer -= deltaTime;
        if (stunTimer <= 0.0f)
        {
            stunned = false;
            stunTimer = 0.0f;
        }
    }

    if (collisionCooldown > 0.0f) //Carsen & Mya. Stop collision bugs.
        collisionCooldown -= deltaTime;
}

void CPUActor::collisionDetect()
{
    //============== Collision stuff --- Carsen & Mya ===========================\\
	// Create and update the AABB for the FPSActor (camera)
    // Get current actor center position
    Vector3 actorPosition = GetPosition();
    Vector3 sizeOfBox = Vector3(200, 200, 200);
    // Calculate AABB min/max based on center and extents
    Vector3 min = actorPosition - sizeOfBox;
    Vector3 max = actorPosition + sizeOfBox;

    // Create and set AABB
    AABB actorBox(min, max);
    mHitBox->SetObjectBox(actorBox);

    //CarActor handles collisions with CPUs and player. CPUS need to collide with each other.
    //Copy and pasted this from CarActor to let CPU's bump each other.
    for each (CPUActor * cpu in GetGame()->GetCPUS())
    {
        if (mHitBox != cpu->getHitBox() && (collisionCooldown <= 0.0f))
        {
            if (Intersect(mHitBox->GetObjectBox(), cpu->getHitBox()->GetObjectBox())) //It can't collide with it's own hitbox! THATS CRAZY -- Carsen & Mya
            {
                //Get the player speed and the CPU speed to determine who damages / pushes who.
                float thisSpeed = getSpeed();
                float otherSpeed = cpu->getSpeed();
                if (thisSpeed > otherSpeed)
                {
                    //Let others figure out if they've been hit.
                }
                else if (otherSpeed > thisSpeed)
                {
                    //applyImpact.
                    applyImpact(thisSpeed);
                }
                else
                {
                    //Equal speed. They'll both applyImpact themselves.
                    applyImpact(otherSpeed * 0.5f);
                }
                collisionCooldown = 0.5f; // Set cooldown to avoid infinite re-hits
            }
        }
    }
}

// Anand & Carson
void CPUActor::ActorInput(const uint8_t* keys)
{
    ////UpdateActor(keys);
    //DecideNewTarget();
    //UpdateMovement();
    //Like in car actor, we want the CPU to be able to take knockback --Carsen & Mya
    mMoveComp->SetForwardSpeed(mCurrentSpeed);
    mMoveComp->SetAngularSpeed(0.0f); //default: no turning. 

    if (!stunned) //Carsen & Mya
    {
        //if (!mHasTarget) //Carson & Anand
        //{
        //    mMoveComp->SetForwardSpeed(0.0f);
        //    mMoveComp->SetAngularSpeed(0.0f);
        //    return;
        //}

        Vector3 forward = GetForward(); //Carson & Anand
        Vector3 toTarget = mTargetPosition - GetPosition(); //Carson & Anand
        float distanceSq = toTarget.LengthSq(); //Carson & Anand
        toTarget.Normalize(); //Carson & Anand

        //Angle to target
        float dot = Vector3::Dot(forward, toTarget); //Carson & Anand
        float angle = Math::Acos(dot); //Carson & Anand

        // Adjust speed based on behavior -- Carsen Mendoza 
        switch (currentBehavior) //Carsen Mendoza
        {
        case CPUBehavior::Chase:
            mForwardSpeed = 2000.0f;
            break;
        case CPUBehavior::Flee:
            mForwardSpeed = 2200.0f; //Maybe drive a little faster when "scared?"
            break;
        default:
            mForwardSpeed = 0.0f;
            break;
        }

        mMoveComp->SetForwardSpeed(mForwardSpeed);

        //Turning logic
        float angularSpeed = 0.0f;
        if (!Math::NearZero(angle, 0.01f))
        {
            Vector3 cross = Vector3::Cross(forward, toTarget);
            angularSpeed = (cross.z > 0 ? 1.0f : -1.0f) * Math::Pi * 0.5f;
        }
        mMoveComp->SetAngularSpeed(angularSpeed);

        //Target reached?
        if (distanceSq <= 100.0f)
        {
            mHasTarget = false;
            currentBehavior = CPUBehavior::Idle;
        }
        mCurrentSpeed = mForwardSpeed;
    }

    collisionDetect(); //Carsen & Mya
}

// Anand & Carson
void CPUActor::SetTargetPosition(const Vector3& target)
{
    mTargetPosition = target;
    mHasTarget = true;
}

// Anand & Carson, reworked by Carsen.
void CPUActor::DecideNewTarget()
{
    CarActor* playerCar = GetGame()->GetPlayerCar(); //Anand / Carson
    Vector3 myPos = GetPosition(); //Anand / Carson
    Vector3 playerPos = playerCar->GetPosition(); //Anand / Carson
    Vector3 toCPU = myPos - playerPos; //Carsen
    float distanceSq = toCPU.Length(); //Carsen

    if (distanceSq > DETECTION_RADIUS * DETECTION_RADIUS) //Carsen Mendoza
    {
        mHasTarget = false;
        currentBehavior = CPUBehavior::Idle;
        return;
    }

    // Normalize direction vectors
    toCPU.Normalize();
    Vector3 playerForward = playerCar->GetForward(); //Carson and Anand
    float facingDot = Vector3::Dot(playerForward, toCPU); //How much the player is facing the CPU

    if (facingDot > 0.5f)
    {
        //Player is generally looking toward CPU => FLEE!!
        Vector3 fleeTarget = myPos + toCPU * 1500.0f; // Run away further along that direction
        SetTargetPosition(fleeTarget);
        currentBehavior = CPUBehavior::Flee;
    }
    else
    {
        //Player is facing away => CHASE
        SetTargetPosition(playerPos);
        currentBehavior = CPUBehavior::Chase;
    }
}