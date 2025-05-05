// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
//
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "CarActor.h"
#include "MeshComponent.h"
#include "Game.h"
#include "Renderer.h"
#include "CarCamera.h"
#include "MoveComponent.h"
#include "AssimpAnimation.h"
#include "AudioComponent.h" //Rene
#include "GameOverScreen.h"
#include "HUD.h" //Mya

CarActor::CarActor(::Game* game) //Rene && Justin && Anand
    : AssimpActor(game, "Assets/MonsterTruck.fbx", 30000.0, "Assets/RacingCar.png"),
    mCurrentSpeed(0.0f),
    mSpeedIncrementTimer(0.0f)
{
    explosionSounds.push_back("event:/HurtinMorning1");
    explosionSounds.push_back("event:/HurtinMorning2");
    explosionSounds.push_back("event:/NeutronStyle");
    explosionSounds.push_back("event:/OMGKill_jk");
    explosionSounds.push_back("event:/aahh1");
    explosionSounds.push_back("event:/aahh2");
    explosionSounds.push_back("event:/aahh3");

    //SetPosition(Vector3(3000, 3000, 0));
    SetScale(140.0);
    Quaternion q(Vector3::UnitZ, Math::Pi / 2);  // Rotate around Y-axis by 90 degrees
    SetRotationOffset(q);

    mMoveComp = new MoveComponent(this);
    mCameraComp = new CarCamera(this);
    mCameraComp->SnapToIdeal();
    deltaTime = (SDL_GetTicks() - game->mTicksCount) / 1000.0f; // Get elapsed time since last frame
    mCameraComp->SetHorzDist(350.0f);

    mHitBox = new BoxComponent(this);
    mHitBox->SetShouldRotate(true);
    //game->addCarBox(mHitBox); //Carsen
    mGame = game;
    HP = 500;

	Shadow = new Actor(game);
	Shadow->SetScale(35.0f);
	MeshComponent* mc = new MeshComponent(Shadow);
	mc->SetMesh(game->GetRenderer()->GetMesh("Assets/Effects/Shadow/Shadow.gpmesh"));

    /*ForwardBall = new Actor(game);
    mc = new MeshComponent(ForwardBall);
    mc->SetMesh(game->GetRenderer()->GetMesh("Assets/Sphere.gpmesh"));
    ForwardBall->SetScale(10.0f);*/

    //Added audio components
    mAudioComp = new AudioComponent(this); //Rene

    mCarAcceleration = mAudioComp->PlayEvent("event:/CarAcceleration");
    mCarAcceleration.SetPaused(true);

    mCarStarting = mAudioComp->PlayEvent("event:/CarStarting");
    mCarStarting.SetPaused(true);

    mCarHorn = mAudioComp->PlayEvent("event:/CarHorn");
    mCarHorn.SetPaused(true);

    mCarDrift = mAudioComp->PlayEvent("event:/CarDrift");
    mCarDrift.SetPaused(true);
    BlowUp = new KaboomEffect(game); //Anand & Justin

}

//========================== Helper functions by Carsen Mendoza ===================
Vector2 FindCollisionNormal(const ConvexPolygon& poly, const Vector2& pos)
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

Vector2 CarActor::GetPosition2D() const
{
    Vector3 pos3D = GetPosition();
    return Vector2(pos3D.x, pos3D.y);
}

//Set the car's forward facing direction based on 2D vector
void CarActor::SetForwardFrom2D(const Vector2& dir)
{
    //Calculate angle from the direction vector
    float angle = Math::Atan2(dir.y, dir.x);

    //Create a quaternion that rotates around Z axis by this angle
    Quaternion rotation(Vector3::UnitZ, angle); //Rotation around Z

    SetRotation(rotation);
}


// Get 2D version of forward vector (ignore Z)
Vector2 CarActor::GetForward2D() const
{
    Vector3 forward3D = GetForward(); 
    return Vector2(forward3D.x, forward3D.y);
}

// Get 2D version of forward vector (ignore Z)
Vector2 CarActor::GetRight2D() const
{
    Vector3 Right3D = GetRight();
    return Vector2(Right3D.x, Right3D.y);
}

//=======================================================================================

void CarActor::applyImpact(float impactSpeed, const Vector3& ImpactDirection) //Mya and Carsen
{
    mMoveComp->SetForwardSpeed(0.0f);
    mMoveComp->SetStrafeSpeed(0.0f);
    //Damage based on impact speed
    int damage = static_cast<int>(impactSpeed * 0.25f);
    HP -= damage * 0.05f;

    stunned = true;
    stunTimer = 0.5f; //double the amount of time as CPU's get. 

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

void CarActor::UpdateActor(float deltaTime)
{
    Vector3 lastGoodPosition = GetPosition();
    Actor::UpdateActor(deltaTime);
    Shadow->SetPosition(GetPosition() - Vector3(0, 0, 250));

    if (boostTimer > 0)
    {
        boostTimer -= deltaTime;
        if (boostTimer < 0.0f)
            boostTimer = 0.0f;
    }

    bool collided = false;
    Vector2 accumulatedCorrection(0.0f, 0.0f);
    Vector2 finalVelocity = GetForward2D() * mCurrentSpeed;
    // ========== Carsen Mendoza --- Immediately after movement, validate ==============
    //Immediately after movement, check for collision
    Vector2 collisionNormal(0.0f, 0.0f);
    for (Rock* rock : GetGame()->GetRocks())
    {
        if (Intersect(rock->GetShape(), mHitBox->GetObjectBox()))
        {
            collided = true;

            //Collision response: Find collision normal
            collisionNormal = FindCollisionNormal(rock->GetShape(), GetPosition2D());

            //Push out slightly along normal
            const float pushbackDistance = -5.0f;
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
        //little different for strafing since... it's different. idk -- Carsen
        float strafeSpeed = mMoveComp->GetStrafeSpeed();
        if (std::abs(strafeSpeed) > 0.0f)
        {
            Vector2 right = GetRight2D(); //Carsen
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
        //If not colliding, restore full velocity (optional, based on design)
        mMoveComp->ClearForwardOverride();
        mMoveComp->ClearStrafeOverride();
    }
    //==========================================================================================

    if (stunned)
    {
        //No braking manually -- just let stun slow naturally -- Carsen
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
        //Brake forward speed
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

        //Brake strafe speed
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

    if (collisionCooldown > 0.0f) //Carsen & Mya. Stop collision bugs.
        collisionCooldown -= deltaTime;
    //==================== boundary stuff. Modified for square bounds -- Carsen ===============
    Vector3 playerPos = GetPosition();
    const float maxDistanceX = 28250.0f; //Half-width of the square
    const float maxDistanceY = 27500.0f; //Half-width of the square
    Vector3 spawnPos = Vector3(1000, -5000, 0);

    //Calculate relative position from center -- Carsen
    Vector3 offset = playerPos - spawnPos;

    //Clamp X and Y to square bounds
    offset.x = std::clamp(offset.x, -maxDistanceX + 50, maxDistanceX - 2350);
    offset.y = std::clamp(offset.y, -maxDistanceY + 350, maxDistanceY - 1050);

    //Set new position within square bounds
    playerPos = spawnPos + offset;

    // Update Position 
    SetPosition(playerPos);


	if (!isRewinding)//sameen
	{
		if (mRewindBuffer.size() >= kMaxRewindFrames)
		{
			mRewindBuffer.erase(mRewindBuffer.begin()); //remove oldest
		}

        RewindState state;
        state.position = GetPosition();
        state.rotation = GetRotation();
        state.speed = mCurrentSpeed;
        mRewindBuffer.push_back(state);
    }
    else if (rewindFrame >= 0 && rewindFrame < mRewindBuffer.size())
    {
        RewindState state = mRewindBuffer[rewindFrame];
        SetPosition(state.position);
        SetRotation(state.rotation);
        mCurrentSpeed = state.speed;
        rewindFrame--;
    }
    else
    {
        isRewinding = false; //stop if buffer ends
    }//sameen's code till here


    // ——— Lose check — runs every frame, not just on input
    if (HP < 1) //Anand
    {
        //slow movement -- Carsen Mendoza
        if (mForwardSpeed > 0)
            mForwardSpeed -= 10;
        else
            mForwardSpeed += 10;

        if (mForwardSpeed <= 0)
            mForwardSpeed = 0;
        mMoveComp->SetForwardSpeed(mForwardSpeed);
        
        int mStrafeSpeed = mMoveComp->GetStrafeSpeed();
        if (mStrafeSpeed > 0)
            mStrafeSpeed -= 10;
        else
            mStrafeSpeed += 10;
        if (mStrafeSpeed <= 0)
            mStrafeSpeed = 0;
        mMoveComp->SetStrafeSpeed(mStrafeSpeed);

        int mAngularSpeed = mMoveComp->GetAngularSpeed();
        if (mAngularSpeed > 0)
            mAngularSpeed -= 1;
        else
            mAngularSpeed += 1;
        if (mAngularSpeed <= 0)
            mAngularSpeed = 0;
        mMoveComp->SetAngularSpeed(mAngularSpeed);

        BlowUp->SetPosition(Vector3(
            GetPosition().x,
            GetPosition().y,
            GetPosition().z + 500));

        //No blow up all the time --Carsen Mendoza
        if (beforeBlowingUpAgain == 200)
        {
            BlowUp->Kaboom();
            beforeBlowingUpAgain = 0;
        }
        beforeBlowingUpAgain++;
    }

}

void CarActor::collisionDetect()
{
    //============== Collision stuff --- Carsen & Mya ===========================\\
    // Create and update the AABB for the FPSActor (camera) -- Carsen Mendoza
    // Get current actor center position
    Vector3 actorPosition = GetPosition();
    Vector3 sizeOfBox = Vector3(300, 300, 300);
    // Calculate AABB min/max based on center and extents
    Vector3 min = actorPosition - sizeOfBox;
    Vector3 max = actorPosition + sizeOfBox;

    // Create and set AABB
    AABB actorBox(min, max);
    mHitBox->SetObjectBox(actorBox);

    //MeshComponent* forwardBall = new MeshComponent(ForwardBall);
    //ForwardBall->SetScale(5.0f);

    for each (CPUActor * cpu in mGame->GetCPUS())
    {
        if (Intersect(mHitBox->GetObjectBox(), cpu->getHitBox()->GetObjectBox()) && (collisionCooldown <= 0.0f))
        {
            mAudioComp->PlayEvent("event:/CarCrash"); //Rene
            //Get the player speed and the CPU speed to determine who damages / pushes who.
            float playerSpeed = getSpeed();
            float cpuSpeed = cpu->getSpeed();

            Vector3 impactDirection = cpu->GetPosition() - GetPosition();
            impactDirection.Normalize();

            if (fabs(playerSpeed) > fabs(cpuSpeed))
            {
                //Player has more speed, transfer some speed or effect to CPU
                cpu->applyImpact(playerSpeed, impactDirection);
            }
            else if (fabs(cpuSpeed) > fabs(playerSpeed))
            {
                //CPU has more speed, transfer some speed or effect to player
                applyImpact(cpuSpeed, impactDirection);
            }
            else
            {
                //Equal speed — maybe bounce or apply minor effect to both?
                applyImpact(cpuSpeed * 0.5f, impactDirection);
                cpu->applyImpact(playerSpeed * 0.5f, impactDirection);
            }
            collisionCooldown = 1.0f;
        }
    }
}


void CarActor::ActorInput(const uint8_t* keys)
{
    if (HP < 1 && !isDead)
    {
        isDead = true;
        //Play a random sound
        int randomIndex = std::rand() % explosionSounds.size();
        mAudioComp->PlayEvent(explosionSounds[randomIndex]);
    }
    //Still apply knockback speed no matter what -- Carsen & Mya
    mMoveComp->SetForwardSpeed(mCurrentSpeed);
    mMoveComp->SetAngularSpeed(0.0f); //default: no turning.

    //Keys for sound by Rene
    bool noDrivingKeys = !keys[SDL_SCANCODE_W] && !keys[SDL_SCANCODE_S];
    bool noDriftKeys = !keys[SDL_SCANCODE_D] && !keys[SDL_SCANCODE_A];
    bool noHornKeys = !keys[SDL_SCANCODE_SPACE];

    mCarStarting.SetPaused(false);

    //Car sounds by Rene
    if (noDrivingKeys && mCarAcceleration.IsValid())//Rene
    {
        mCarAcceleration.SetPaused(true);
        mCarAcceleration.Restart();
    }

    if (noDriftKeys && mCarDrift.IsValid())//Rene
    {
        mCarDrift.SetPaused(true);
        mCarDrift.Restart();
    }

    if (noHornKeys && mCarHorn.IsValid())//Rene
    {
        mCarHorn.SetPaused(true);
        mCarHorn.Restart();
    }

    if (keys[SDL_SCANCODE_SPACE])//Rene
    {
        mCarHorn.SetPaused(false);
    }

    if (!stunned) //Carsen & Mya
    {
        // Speed parameters
        const float maxSpeed = 5500.0f;
        const float lowestSpeed = -2500.0f;
        const float speedIncrement = 5.0f;
        const float decelerationRate = 5.0f;

        float angularSpeed = 0.0f;


		// Movement controls
		if (keys[SDL_SCANCODE_W])
		{
			mCurrentSpeed += speedIncrement * deltaTime;
			if (mCurrentSpeed > maxSpeed)
				mCurrentSpeed = maxSpeed;
            mCarAcceleration.SetPaused(false);
            mCarStarting.SetPaused(true);
		}
		else if (keys[SDL_SCANCODE_S])
		{
			mCurrentSpeed -= speedIncrement * deltaTime;
			if (mCurrentSpeed < lowestSpeed)
				mCurrentSpeed = lowestSpeed;
            mCarAcceleration.SetPaused(false);
            mCarStarting.SetPaused(true);
		}
		else
		{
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
		}

        if (keys[SDL_SCANCODE_A])
        {
            angularSpeed = -Math::Pi;
            mCarDrift.SetPaused(false);
        }
        if (keys[SDL_SCANCODE_D])
        {
            angularSpeed = Math::Pi;
            mCarDrift.SetPaused(false);
        }

        // rewind with R key
        if (keys[SDL_SCANCODE_R])//sameen
        {
            if (!isRewinding && mRewindBuffer.size() > 0)//sameen
            {
                mAudioComp->PlayEvent("event:/TimeTravel");//Rene
                isRewinding = true;//sameen
                rewindFrame = static_cast<int>(mRewindBuffer.size()) - 1;//sameen
            }
        }

        // Carson
        // Gives the user the power to increase base speed
        bool boostKeyPressed = keys[SDL_SCANCODE_LSHIFT] && keys[SDL_SCANCODE_W];

        if (boostKeyPressed)
        {
            if (!mBoostKeyPressedLastFrame)
            {
                mAudioComp->PlayEvent("event:/CarBoost");//Rene

                mGame->GetHUD()->SetBoostState(true); //Mya
            }

            if (boost >= 10 && boostTimer == 0)
            {
                mCurrentSpeed += 3500;
                // Reduces from the total boost amount per frame when used
                boost -= 15; //Changed from 10 -> 20 -> 15
                if (boost <= 0)
                {
                    boost = 0;
                    boostTimer = 3.5f; //~5 second cooldown -- Carsen Mendoza
                }
            }
        }

        else if (mBoostKeyPressedLastFrame) //Mya
        {
            //Mya: notifying HUD that boost isn't active
            if (mGame->GetHUD())
            {
                mGame->GetHUD()->SetBoostState(false);
            }
        }

        else //If not pressing W AND shift, regen.
        {
            // Carson
            // Regenerates the boost amount per frame when not
            // using boost
            if (boost <= 2500) //no infinite boost! -- Carsen Mendoza & Carson Smith
            {
                boost += 30; //Get it faster if you locked yourself! -- Carsen Mendoza & Carson Smith
            }
        }

        mBoostKeyPressedLastFrame = boostKeyPressed;

		mMoveComp->SetForwardSpeed(mCurrentSpeed);
		mMoveComp->SetAngularSpeed(angularSpeed);

        // Adjust horizontal distance of camera based on speed
        if (!Math::NearZero(mCurrentSpeed))
        {
            float time = SDL_GetTicks() * 0.1;
            mCameraComp->SetHorzDist(tanf(time));

        }
        else
        {
            mCameraComp->SetHorzDist(350.0f);
        }
    }

    // Always check collisions (even when stunned)
    collisionDetect();
}

void CarActor::SetVisible(bool visible)
{
    mMeshComp->SetVisible(visible);
}