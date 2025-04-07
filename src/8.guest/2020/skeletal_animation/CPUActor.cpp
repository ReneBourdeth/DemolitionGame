///*
//================================================
//Implementation of CPUActor
//Implemented by Anand-Ochir Amartuvshin
//================================================
//*/
//#include "CPUActor.h"
//#include "MoveComponent.h"
//#include "Game.h"
//#include "Math.h"
//#include <cstdlib>
//
//CPUActor::CPUActor(Game* game)
//    : CarActor(game),
//    mTargetPosition(Vector3::Zero),
//    mDecisionTimer(0.0f),
//    mMaxDecisionTime(1.5f),
//    mHasTarget(false)
//{
//    SetScale(70.0f);
//    mMoveComp = new MoveComponent(this);
//}
//
//void CPUActor::UpdateActor(float deltaTime)
//{
//    CarActor::UpdateActor(deltaTime);
//
//    // Update decision timer and decide new target if needed
//    mDecisionTimer += deltaTime;
//    if (mDecisionTimer >= mMaxDecisionTime || !mHasTarget)
//    {
//        DecideNewTarget();
//        mDecisionTimer = 0.0f; // Reset timer after decision
//    }
//
//    // Update movement every frame
//    UpdateMovement(deltaTime);
//}
//
//void CPUActor::SetTargetPosition(const Vector3& target)
//{
//    mTargetPosition = target;
//    mHasTarget = true;
//}
//
//void CPUActor::UpdateMovement(float deltaTime)
//{
//    if (!mHasTarget)
//    {
//        mMoveComp->SetForwardSpeed(0.0f);
//        mMoveComp->SetAngularSpeed(0.0f);
//        return;
//    }
//
//    // Calculate direction to target
//    Vector3 forward = GetForward();
//    Vector3 toTarget = mTargetPosition - GetPosition();
//    float distanceSq = toTarget.LengthSq();
//    toTarget.Normalize();
//
//    // Calculate angle between forward direction and target
//    float dot = Vector3::Dot(forward, toTarget);
//    float angle = Math::Acos(dot);
//
//    // Set forward speed for chasing
//    float forwardSpeed = 2800.0f; // Slightly slower than player
//    mMoveComp->SetForwardSpeed(forwardSpeed);
//
//    float angularSpeed = 0.0f;
//    if (!Math::NearZero(angle, 0.01f)) 
//    {
//        Vector3 cross = Vector3::Cross(forward, toTarget);
//        angularSpeed = (cross.z > 0 ? 1.0f : -1.0f) * Math::Pi * 0.5f;
//        mMoveComp->SetAngularSpeed(angularSpeed);
//    }
//    else
//    {
//        mMoveComp->SetAngularSpeed(0.0f);
//    }
//
//    // Check if close enough to target
//    if (distanceSq <= 100.0f) 
//    {
//        mHasTarget = false; 
//    }
//}
//
//void CPUActor::DecideNewTarget()
//{
//    CarActor* playerCar = GetGame()->GetPlayerCar();
//
//    Vector3 myPos = GetPosition();
//    Vector3 playerPos = playerCar->GetPosition();
//    float distanceSq = (myPos - playerPos).LengthSq();
//
//    if (distanceSq < DETECTION_RADIUS * DETECTION_RADIUS)
//    {
//        // Player in range, chase their current position
//        SetTargetPosition(playerPos);
//    }
//    else
//    {
//        // Player out of range, stop moving
//        mHasTarget = false;
//        mTargetPosition = myPos; 
//    }
//}