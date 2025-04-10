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
    HP = 500;
    game->addCPU(this);
}

void CPUActor::applyImpact(float impactSpeed)
{
    int damage = static_cast<int>(impactSpeed * 0.5f);

    HP -= damage;
    mCurrentSpeed *= 0.8f; // Dampens speed on hit, tweak as needed
}

// Anand & Carson
void CPUActor::UpdateActor(float deltaTime)
{
    AssimpActor::UpdateActor(deltaTime);

    // Update decision timer and decide new target if needed
    mDecisionTimer += deltaTime;
    if (mDecisionTimer >= mMaxDecisionTime || !mHasTarget)
    {
        //DecideNewTarget();
        mDecisionTimer = 0.0f; // Reset timer after decision
    }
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
}

// Anand & Carson
void CPUActor::ActorInput(const uint8_t* keys)
{
    ////UpdateActor(keys);
    //DecideNewTarget();
    //UpdateMovement();
    if (!mHasTarget)
    {
        mMoveComp->SetForwardSpeed(0.0f);
        mMoveComp->SetAngularSpeed(0.0f);

    }

    // Calculate direction to target
    Vector3 forward = GetForward();
    Vector3 toTarget = mTargetPosition - GetPosition();
    float distanceSq = toTarget.LengthSq();
    toTarget.Normalize();

    // Calculate angle between forward direction and target
    float dot = Vector3::Dot(forward, toTarget);
    float angle = Math::Acos(dot);

    // Set forward speed for chasing
    mForwardSpeed = 2000.0f; // Slightly slower than player
    mMoveComp->SetForwardSpeed(mForwardSpeed);

    float angularSpeed = 0.0f;
    if (!Math::NearZero(angle, 0.01f))
    {
        Vector3 cross = Vector3::Cross(forward, toTarget);
        angularSpeed = (cross.z > 0 ? 1.0f : -1.0f) * Math::Pi * 0.5f;
        mMoveComp->SetAngularSpeed(angularSpeed);
    }
    else
    {
        mMoveComp->SetAngularSpeed(0.0f);
    }

    // Check if close enough to target
    if (distanceSq <= 100.0f)
    {
        mHasTarget = false;
    }
    mCurrentSpeed = mForwardSpeed;
    
    collisionDetect();
}

// Anand & Carson
void CPUActor::SetTargetPosition(const Vector3& target)
{
    mTargetPosition = target;
    mHasTarget = true;
}

// Anand & Carson
void CPUActor::DecideNewTarget()
{
    CarActor* playerCar = GetGame()->GetPlayerCar();

    Vector3 myPos = GetPosition();
    Vector3 playerPos = playerCar->GetPosition();
    float distanceSq = (myPos - playerPos).LengthSq();

    if (distanceSq < DETECTION_RADIUS * DETECTION_RADIUS)
    {
        // Player in range, chase their current position
        SetTargetPosition(playerPos);
    }
    else
    {
        // Player out of range, stop moving
        mHasTarget = false;
        mTargetPosition = myPos;
    }
}