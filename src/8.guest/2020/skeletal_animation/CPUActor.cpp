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
#include "AudioComponent.h" //Rene
#include "AudioSystem.h"

int CPUActor::mNextID = 1; //Mya

// Anand & Carson
CPUActor::CPUActor(Game* game)
    : AssimpActor(game, "Assets/MonsterTruck.fbx", 30000.0, "Assets/RacingCar.png"),
    mTargetPosition(Vector3::Zero),
    mDecisionTimer(0.0f),
    mMaxDecisionTime(1.5f),
    mHasTarget(false),
    mID(mNextID++) //Mya
{
    explosionSounds.push_back("event:/HurtinMorning1");
    explosionSounds.push_back("event:/HurtinMorning2");
    explosionSounds.push_back("event:/NeutronStyle");
    explosionSounds.push_back("event:/OMGKill_jk");
    explosionSounds.push_back("event:/aahh1");
    explosionSounds.push_back("event:/aahh2");
    explosionSounds.push_back("event:/aahh3");

    //Added audio components
    mAudioComp = new AudioComponent(this); //Rene

    Quaternion q(Vector3::UnitZ, Math::Pi / 2);  // Rotate around Y-axis by 90 degrees
    SetRotationOffset(q);
    SetScale(140.0f);
    mMoveComp = new MoveComponent(this);
    mHitBox = new BoxComponent(this);
    mHitBox->SetShouldRotate(true);
    //game->addCarBox(mHitBox);//Carsen

    HP = 400;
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
    mMoveComp->SetForwardSpeed(0.0f);
    mMoveComp->SetStrafeSpeed(0.0f);
    //Damage based on impact speed
    int damage = static_cast<int>(impactSpeed * 0.25f);
    HP -= damage * 0.05f;

    stunned = true;
    stunTimer = 0.25f;

    //Normalize the impact direction to be safe
    Vector3 normImpact = ImpactDirection;
    normImpact.Normalize();

    //Get local axes
    Vector3 forward = GetForward();
    Vector3 right = GetRight();

    float forwardImpact = Vector3::Dot(normImpact, forward);
    float strafeImpact = Vector3::Dot(normImpact, right);

    //Scale the pushback
    float knockbackForce = impactSpeed * 1.5f;

    // Apply impact force along local axes
    mMoveComp->SetForwardSpeed(forwardImpact * knockbackForce);
    mMoveComp->SetStrafeSpeed(strafeImpact * knockbackForce);
}


//========================== Helper functions by Carsen Mendoza =====================
Vector2 CPUActor::FindCollisionNormal(const ConvexPolygon& poly, const Vector2& pos)
{
    float closestDistSq = FLT_MAX;
    Vector2 bestNormal;

    for (size_t i = 0; i < poly.mVertices.size(); ++i)
    {
        Vector2 p1 = poly.mVertices[i];
        Vector2 p2 = poly.mVertices[(i + 1) % poly.mVertices.size()];

        Vector2 edge = p2 - p1;
        Vector2 normal(-edge.y, edge.x); // Perpendicular (90 degrees)
        normal.Normalize();

        // Find closest point on the edge
        float t = Vector2::Dot(pos - p1, edge) / edge.LengthSq();
        t = Math::Clamp(t, 0.0f, 1.0f);
        Vector2 closestPoint = p1 + edge * t;
        float distSq = (pos - closestPoint).LengthSq();

        if (distSq < closestDistSq)
        {
            closestDistSq = distSq;
            bestNormal = normal;
        }
    }

    return bestNormal;
}

Vector2 CPUActor::GetPosition2D() const
{
    Vector3 pos3D = GetPosition();
    return Vector2(pos3D.x, pos3D.y);
}

//Set the car's forward facing direction based on 2D vector
void CPUActor::SetForwardFrom2D(const Vector2& dir)
{
    //Calculate angle from the direction vector
    float angle = Math::Atan2(dir.y, dir.x);

    //Create a quaternion that rotates around Z axis by this angle
    Quaternion rotation(Vector3::UnitZ, angle); //Rotation around Z

    SetRotation(rotation);
}


// Get 2D version of forward vector (ignore Z)
Vector2 CPUActor::GetForward2D() const
{
    Vector3 forward3D = GetForward();
    return Vector2(forward3D.x, forward3D.y);
}

// Get 2D version of forward vector (ignore Z)
Vector2 CPUActor::GetRight2D() const
{
    Vector3 Right3D = GetRight();
    return Vector2(Right3D.x, Right3D.y);
}

//=======================================================================================

// Anand & Carson
void CPUActor::UpdateActor(float deltaTime)
{
    Vector3 lastGoodPosition = GetPosition(); //Carsen
    Actor::UpdateActor(deltaTime);
    Shadow->SetPosition(GetPosition() - Vector3(0, 0, 250));

    bool collided = false; //Carsen
    Vector2 accumulatedCorrection(0.0f, 0.0f); //Carsen
    Vector2 finalVelocity = GetForward2D() * mCurrentSpeed; //Carsen
    // ========== Carsen Mendoza & Justin  --- Immediately after movement, validate ==============
    // Immediately after movement, check for collision
    Vector2 collisionNormal = Vector2(0, 0);
    for (Rock* rock : GetGame()->GetRocks())
    {
        if (Intersect(rock->GetShape(), mHitBox->GetObjectBox()))
        {
            collided = true;

            //Collision response: Find collision normal
            collisionNormal = FindCollisionNormal(rock->GetShape(), GetPosition2D());

            //Push out slightly along normal
            const float pushbackDistance = -20.0f;
            accumulatedCorrection += collisionNormal * pushbackDistance;

            //Project velocity to slide along the wall
            float intoWall = Vector2::Dot(finalVelocity, collisionNormal);
            finalVelocity -= collisionNormal * intoWall;
        }
    }

    if (collided)
    {
        // Apply accumulated position correction
        Vector3 currentPos = GetPosition();
        currentPos.x += accumulatedCorrection.x;
        currentPos.y += accumulatedCorrection.y;
        SetPosition(currentPos);

        //==== Handle forward sliding ====
        mCurrentSpeed = finalVelocity.Length();
        if (mCurrentSpeed > 0.0f)
        {
            Vector2 correctedDirection = finalVelocity;
            correctedDirection.Normalize();

            Vector3 moveDir(correctedDirection.x, correctedDirection.y, 0.0f);
            mMoveComp->SetForwardOverride(moveDir);
            mMoveComp->SetForwardSpeed(mCurrentSpeed);
        }

        // ==== Handle strafe sliding ====
        float strafeSpeed = mMoveComp->GetStrafeSpeed();
        if (std::abs(strafeSpeed) > 0.0f)
        {
            Vector2 right = GetRight2D(); // You may need to implement this if not available
            Vector2 strafeVec = right * strafeSpeed;

            float intoWall = Vector2::Dot(strafeVec, collisionNormal);
            Vector2 projectedStrafe = strafeVec - collisionNormal * intoWall;

            if (projectedStrafe.LengthSq() > 0.0f)
            {
                projectedStrafe.Normalize();
                Vector3 strafeDir(projectedStrafe.x, projectedStrafe.y, 0.0f);
                mMoveComp->SetStrafeOverride(strafeDir);
            }
        }
    }
    else
    {
        // If not colliding, restore full velocity (optional, based on design)
        mMoveComp->ClearForwardOverride();
        // Don’t forcibly stop — only stop if some other condition dictates it
        // mMoveComp->SetForwardSpeed(0.0f); ← You can remove this or add a better stop condition
    }

    healthBar->UpdateActor(deltaTime);
    mLastPosition = GetPosition(); //See note in .h -- Carsen Mendoza
    //============== Collision stuff --- Carsen & Mya ===========================\\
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
                mAudioComp->PlayEvent("event:/CarCrash"); //Rene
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
                collisionCooldown = 0.35f; // Set cooldown to avoid infinite re-hits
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

    if (HP < 1)
    {
        BlowUp->SetPosition(Vector3(GetPosition().x, GetPosition().y, GetPosition().z + 500));
        if (mDeathFrames == 16)
        {
            BlowUp->Kaboom();
            //Play a random sound
            int randomIndex = std::rand() % explosionSounds.size();
            GetGame()->GetAudioSystem()->PlayEvent(explosionSounds[randomIndex]);
        }
        mDeathFrames--;
        if (mDeathFrames <= 0)
        {
            SetState(Actor::EDead);
            Shadow->SetState(Actor::EDead);
            GetGame()->removeCPU(this);
        }
    }

    if (!stunned) //Carsen & Mya
    {
        // Speed change parameters — similar to player car
        const float accelRate = 10.0f;       // Acceleration rate
        const float decelRate = 5.0f;        // Deceleration rate

        //======================= Avoid objects --- Carsen -- 4/30/25 ====================
        const float obstacleAvoidRadius = 2000.0f;
        Vector3 avoidanceVector(0.0f, 0.0f, 0.0f);
        Vector3 botPos = GetPosition();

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
            mForwardSpeed = 7750.0f; //I think they should drive faster when they're chasing! They should WANT to get you so bad!!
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
        collisionDetect(); //Carsen & Mya
        //Now, for the real avvoidance logic... this is going to be a headache -- Carsen Mendoza
        //Its not the same since objects aren't always in the exact same place... sooo... gl me.
        for (Rock* rock : GetGame()->GetRocks())
        {
            for (const Vector2& pt : rock->GetPoints())
            {
                Vector2 toBot2D = Vector2(botPos.x, botPos.y) - pt;
                float dist = toBot2D.Length();

                if (dist < obstacleAvoidRadius && dist > 1.0f) // prevent divide-by-zero
                {
                    //Weight by inverse distance (closer = stronger repulsion)
                    float strength = 1.0f - (dist / obstacleAvoidRadius);
                    Vector2 awayFromPt = toBot2D;
                    awayFromPt.Normalize();
                    avoidanceVector += Vector3(awayFromPt.x, awayFromPt.y, 0.0f) * strength;
                }
            }
        }

        if (avoidanceVector.LengthSq() > 0.01f)
        {
            avoidanceVector.Normalize();

            Vector3 forward = GetForward();
            float dot = Vector3::Dot(forward, avoidanceVector);
            float angle = Math::Acos(dot);

            float angularSpeed = 0.0f;
            const float maxTurnSpeed = Math::Pi * 0.75f;

            if (angle > 0.05f)
            {
                Vector3 cross = Vector3::Cross(forward, avoidanceVector);
                float direction = (cross.z > 0 ? 1.0f : -1.0f);
                angularSpeed = direction * Math::Min(angle, maxTurnSpeed);
            }

            mMoveComp->SetAngularSpeed(angularSpeed);
            mMoveComp->SetForwardSpeed(mForwardSpeed * 0.95f); // Slow down slightly

            return; //Skip rest of logic, just turn away this frame
        }

        //========= Boundary Avoidance Logic --- Carsen & Justin =============
        const float boundaryRadius = 25000.0f;
        const float boundaryBuffer = 4000.0f; //How early we start avoiding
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