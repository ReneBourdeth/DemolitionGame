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
#include "Renderer.h"

// Anand & Carson
CPUActor::CPUActor(Game* game)
    : AssimpActor(game, "Assets/MonsterTruck.fbx", 30000.0, "Assets/RacingCar.png"),
    mTargetPosition(Vector3::Zero),
    mDecisionTimer(0.0f),
    mMaxDecisionTime(1.5f),
    mHasTarget(false)
{
    Quaternion q(Vector3::UnitZ, Math::Pi / 2);  // Rotate around Y-axis by 90 degrees
    SetRotationOffset(q);
    SetScale(140.0f);
    mMoveComp = new MoveComponent(this);
    mHitBox = new BoxComponent(this);
    mHitBox->SetShouldRotate(true);
    //game->addCarBox(mHitBox);//Carsen

    HP = 200;
    game->addCPU(this);
    BlowUp = new KaboomEffect(game);
    healthBar = new HPEffect(game);
    healthBar->Display(this);

    Shadow = new Actor(game);
    Shadow->SetScale(35.0f);
    MeshComponent* mc = new MeshComponent(Shadow);
    mc->SetMesh(game->GetRenderer()->GetMesh("Assets/Effects/Shadow/Shadow.gpmesh"));

    /*ForwardBall = new Actor(game);
    mc = new MeshComponent(ForwardBall);
    mc->SetMesh(game->GetRenderer()->GetMesh("Assets/Sphere.gpmesh"));
    ForwardBall->SetScale(10.0f);*/
}

void CPUActor::applyImpact(float impactSpeed, const Vector3& ImpactDirection) //Mya and Carsen
{
    int damage = int(impactSpeed * 0.25f);
    HP -= damage * 0.05f;

    stunned = true;
    stunTimer = 0.750f;

    // Get the car's forward and right directions
    Vector3 forward = GetForward(); //Added by Carsen to get better collisions.
    Vector3 right = GetRight();

    // Project impact direction onto car's forward and right vectors
    float forwardImpact = Vector3::Dot(ImpactDirection, forward); //How much the impact pushes forward/backward?
    float strafeImpact = Vector3::Dot(ImpactDirection, right);    //How much the impact pushes sideways?

    // Apply scaled impacts
    mMoveComp->SetForwardSpeed(mMoveComp->GetForwardSpeed() + forwardImpact * (1.5*impactSpeed));
    mMoveComp->SetStrafeSpeed(mMoveComp->GetStrafeSpeed() + strafeImpact * (1.5*impactSpeed));
}


// Anand & Carson
void CPUActor::UpdateActor(float deltaTime)
{
    AssimpActor::UpdateActor(deltaTime);
    Shadow->SetPosition(GetPosition() - Vector3(0, 0, 255));
    healthBar->UpdateActor(deltaTime);
    mLastPosition = GetPosition(); //See note in .h -- Carsen Mendoza
    //============== Collision stuff --- Carsen & Mya ===========================\\
	// Create and update the AABB for the FPSActor (camera)
    // Get current actor center position
    Vector3 actorPosition = GetPosition();
    Vector3 sizeOfBox = Vector3(300, 300, 300);
    // Calculate AABB min/max based on center and extents
    Vector3 min = actorPosition - sizeOfBox;
    Vector3 max = actorPosition + sizeOfBox;

    // Create and set AABB
    AABB actorBox(min, max);
    mHitBox->SetObjectBox(actorBox);

    // Update decision timer and decide new target if needed
    mDecisionTimer += deltaTime;
    if (mDecisionTimer >= mMaxDecisionTime || !mHasTarget)
    {
        DecideNewTarget();
        mDecisionTimer = 0.0f; // Reset timer after decision
    }

    if (stunned)
    {
        // No braking manually -- just let stun slow naturally
        stunTimer -= deltaTime;
        if (stunTimer <= 0.0f)
        {
            stunned = false;
            stunTimer = 0.0f;
        }
    }

    if (!stunned)
    {
        float decelerationRate = 65.0f;
        // Brake forward speed
        if (mCurrentSpeed > 0)
        {
            mCurrentSpeed -= decelerationRate * deltaTime;
            if (mCurrentSpeed < 0)
                mCurrentSpeed = 0;
        }
        else if (mCurrentSpeed < 0)
        {
            mCurrentSpeed += decelerationRate * deltaTime;
            if (mCurrentSpeed > 0)
                mCurrentSpeed = 0;
        }

        // Brake strafe speed
        if (mMoveComp->GetStrafeSpeed() > 0)
        {
            mMoveComp->SetStrafeSpeed(mMoveComp->GetStrafeSpeed() - decelerationRate);
            if (mMoveComp->GetStrafeSpeed() < 0)
                mMoveComp->SetStrafeSpeed(0);
        }
        else if (mMoveComp->GetStrafeSpeed() < 0)
        {
            mMoveComp->SetStrafeSpeed(mMoveComp->GetStrafeSpeed() + decelerationRate);
            if (mMoveComp->GetStrafeSpeed() > 0)
                mMoveComp->SetStrafeSpeed(0);
        }
    }

    //==================== boundary stuff. Modified for square bounds -- Carsen ===============
    Vector3 playerPos = GetPosition();
    const float maxDistanceX = 28250.0f; // Half-width of the square
    const float maxDistanceY = 27500.0f; // Half-width of the square
    Vector3 spawnPos = Vector3(1000, -5000, 0);

    // Calculate relative position from center
    Vector3 offset = playerPos - spawnPos;

    //Clamp X and Y to square bounds
    offset.x = std::clamp(offset.x, -maxDistanceX + 50, maxDistanceX - 2350);
    offset.y = std::clamp(offset.y, -maxDistanceY - 100, maxDistanceY - 1550);

    //Set new position within square bounds
    playerPos = spawnPos + offset;

    // Update Position
    SetPosition(playerPos);

    if (collisionCooldown > 0.0f) //Carsen & Mya. Stop collision bugs.
        collisionCooldown -= deltaTime;

    //Vector3 forward = GetForward(); //for debugging purposes. I want to see which way a car is facing.
    //Vector3 position = GetPosition();
    //float offsetDistance = 500.0f; //500 units ahead

    //Vector3 ballPosition = position + (forward * offsetDistance);

    //ForwardBall->SetPosition(ballPosition);
}

void CPUActor::collisionDetect()
{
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

                Vector3 impactDirection = cpu->GetPosition() - GetPosition();
                impactDirection.Normalize();

                if (fabs(thisSpeed) > fabs(otherSpeed)) //get absolute values of speeds. Negative direction technically less speed - Carsen
                {
                    //Let others figure out if they've been hit.
                }
                else if (fabs(otherSpeed) > fabs(thisSpeed))
                {
                    //applyImpact.
                    applyImpact(thisSpeed, impactDirection);
                }
                else
                {
                    //Equal speed. They'll both applyImpact themselves.
                    applyImpact(otherSpeed * 0.5f, impactDirection);
                }
                collisionCooldown = 0.75f; // Set cooldown to avoid infinite re-hits
            }
        }
    }
}

//Anand & Carson, reworked by Carsen.
void CPUActor::ActorInput(const uint8_t* keys)
{
    //Like in car actor, we want the CPU to be able to take knockback --Carsen & Mya
    mMoveComp->SetForwardSpeed(mCurrentSpeed);
    mMoveComp->SetAngularSpeed(0.0f); //default: no turning. 

    if (!stunned) //Carsen & Mya
    {
        // Speed change parameters — similar to player car
        const float accelRate = 10.0f;       // Acceleration rate
        const float decelRate = 5.0f;        // Deceleration rate

        //========= Boundary Avoidance Logic --- Carsen =============
        const float boundaryRadius = 25000.0f;
        const float boundaryBuffer = 2000.0f; //How early we start avoiding
        Vector3 pos = GetPosition();
        Vector3 fromCenter = pos - Vector3(0, 0, 0);
        float distFromCenter = fromCenter.Length();

        //Check if we're getting too close to the boundary. Bots often get stuck on the edge.
        if (distFromCenter >= boundaryRadius - boundaryBuffer)
        {
            //Compute a turn-away direction by steering toward the center (opposite of 'fromCenter')
            Vector3 forward = GetForward();
            Vector3 avoidDir = (-1 * (fromCenter));
            avoidDir.Normalize();

            float dot = Vector3::Dot(forward, avoidDir);
            float angle = Math::Acos(dot);

            float angularSpeed = 0.0f;
            const float maxTurnSpeed = Math::Pi * 0.50f;

            if (angle > 0.05f)
            {
                Vector3 cross = Vector3::Cross(forward, avoidDir);
                float direction = (cross.z > 0 ? 1.0f : -1.0f);
                angularSpeed = direction * Math::Min(angle, maxTurnSpeed);
            }

            // Force turning and slow down a little when turning.
            mMoveComp->SetAngularSpeed(angularSpeed);
            mMoveComp->SetForwardSpeed(mForwardSpeed * 0.9f);
            return; //Skip rest of logic, just turn away this frame
        }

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
            mForwardSpeed = 8750.0f; //I think they should drive faster when they're chasing! They should WANT to get you so bad!!
            break;
        case CPUBehavior::Flee:
            mForwardSpeed = 4250.0f;
            break;
        default:
            mForwardSpeed = 0.0f;
            break;
        }

        // Gradual acceleration/deceleration
        if (mCurrentSpeed < mForwardSpeed)
        {
            mCurrentSpeed += accelRate * deltaTime;
            if (mCurrentSpeed > mForwardSpeed)
                mCurrentSpeed = mForwardSpeed;
        }
        else if (mCurrentSpeed > mForwardSpeed)
        {
            mCurrentSpeed -= decelRate * deltaTime;
            if (mCurrentSpeed < mForwardSpeed)
                mCurrentSpeed = mForwardSpeed;
        }

        mMoveComp->SetForwardSpeed(mCurrentSpeed);

        //Turning logic
        float angularSpeed = 0.0f;
        const float maxTurnSpeed = Math::Pi * 0.25f;
        if (angle > 0.05f)
        {
            Vector3 cross = Vector3::Cross(forward, toTarget);
            float direction = (cross.z > 0 ? 1.0f : -1.0f);
            angularSpeed = direction * Math::Min(angle, maxTurnSpeed);
        }
        mMoveComp->SetAngularSpeed(angularSpeed);

        //Target reached?
        if (distanceSq <= 1.0f)
        {
            mHasTarget = false;
            currentBehavior = CPUBehavior::Idle;
        }
        mCurrentSpeed = mForwardSpeed;
    }
    collisionDetect(); //Carsen & Mya
    if (HP < 1)
    {
        BlowUp->SetPosition(Vector3(GetPosition().x, GetPosition().y, GetPosition().z + 500));
        if (mDeathFrames == 16)
        {
            BlowUp->Kaboom();
        }
        mDeathFrames--;
        if (mDeathFrames <= 0)
        {
            SetState(Actor::EDead);
            Shadow->SetState(Actor::EDead);
            GetGame()->removeCPU(this);
        }
    }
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
        if (fabs(playerCar->GetCurrentSpeed()) < fabs(mCurrentSpeed)) //commit to ramming if speed is higher. Why change when about to get a hit? -- Carsen Mendoza
        {
            //Player is generally looking toward CPU => FLEE!!
            Vector3 fleeTarget = myPos + toCPU * 1500.0f; //Run away further along that direction
            SetTargetPosition(fleeTarget);
            currentBehavior = CPUBehavior::Flee;
        }
    }
    else
    {
        //Player is facing away => CHASE
        SetTargetPosition(playerPos);
        currentBehavior = CPUBehavior::Chase;
    }
}