/*
================================================
CPUActor which inherits from CarActor

Implemented by Anand-Ochir Amartuvshin and Carson Smith
================================================
*/
#pragma once
#include "AssimpActor.h"
#include "CarActor.h"
#include "CarCamera.h"
#include "BoxComponent.h"
#include "KaboomEffect.h"
#include "HPEffect.h"
#include "Game.h"
#include "SoundEvent.h" //Rene


enum class CPUBehavior
{
    Idle,
    Chase,
    Flee
};

// Anand & Carson
class CPUActor : public AssimpActor
{
public:
    CPUActor(class Game* game);
    ~CPUActor() = default;
    virtual void UpdateActor(float deltaTime) override;
    void SetTargetPosition(const Vector3& target);
    void ActorInput(const uint8_t* keys) override;
    void applyImpact(float impactSpeed, const Vector3& impactDirection);

    int getSpeed() { return mCurrentSpeed; }
    int getHp() { return HP;  }
    int getID() const { return mID; } //Mya: for leaderboard
    std::string getName() { return mName; } //Mya

    class MoveComponent* mMoveComp;
    BoxComponent* getHitBox() { return mHitBox; }

    const Vector3& GetLastPosition() const { return mLastPosition; } //Carsen Mendoza
    Vector2 GetPosition2D() const;
    void SetForwardFrom2D(const Vector2& dir);
    Vector2 GetForward2D() const;
    Vector2 GetRight2D() const;
    Vector2 FindCollisionNormal(const ConvexPolygon& poly, const Vector2& pos);

private:
    class AudioComponent* mAudioComp; //Rene
    void collisionDetect();
    int HP;
    BoxComponent* mHitBox;

    CPUBehavior currentBehavior = CPUBehavior::Idle;
    Vector3 mTargetPosition;
    float mDecisionTimer;
    float mMaxDecisionTime;
    bool mHasTarget;

    float deltaTime;
    float mCurrentSpeed;
    float mSpeedIncrementTimer;
    float mForwardSpeed = 0.0f;
    float mTimeSinceLastIncrease = 0.0f;
    //class CarCamera* mCameraComp;
    class MeshComponent* mMeshComp;

    //Detection radius for finding targets -- Carson & ANAND
    static constexpr float DETECTION_RADIUS = 7500.0f; //Carsen changed it from 10 -> 2500

    //Helper functions for bot's decision
    void DecideNewTarget(); //Carson and Anand --> Reworked by Carsen

    //For crashouts.
    bool stunned = false; //Carsen & Mya
    float stunTimer = 0.0f; //duration left for being stunned
    float collisionCooldown = 0.0f; //bots get stuck. This stops collisions from happening so often.

    //for dying.
    class HPEffect* healthBar;
    class KaboomEffect* BlowUp;
    int mDeathFrames = 20;
    bool mIsDying = false; //is enemy dying?
    Actor* Shadow;
    //Actor* ForwardBall;
    //for collisions with inanimate Objects --- Carsen Mendoza
    Vector3 mLastPosition;

    std::vector<std::string> explosionSounds;

    //Mya: leaderboard
    static int mNextID;
    int mID;
    std::string mName;
};
