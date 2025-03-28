#include "CarPhysics.h"

CarPhysics::CarPhysics(float maxSpeed, float maxAcceleration, float maxHealth)
    : mMaxSpeed(maxSpeed), mMaxAcceleration(maxAcceleration), mHealth(maxHealth),
    mTopSpeed(maxSpeed), mSpeed(0), mAcceleration(0), mFriction(0.05f), mGravity(0)
{
    // Start the car at the origin
    mPositionX = 0;
    mPositionY = 0;

    // Initial velocities are zero
    mVelocityX = 0;
    mVelocityY = 0;
}

void CarPhysics::Update(float deltaTime)
{
    // Apply friction if the car is not accelerating
    if (mAcceleration == 0)
    {
        mSpeed -= mSpeed * mFriction * deltaTime;
    }

    // Update speed based on acceleration
    mSpeed += mAcceleration * deltaTime;
    if (mSpeed > mTopSpeed) mSpeed = mTopSpeed;

    // Update position based on velocity
    mPositionX += mVelocityX * deltaTime;
    mPositionY += mVelocityY * deltaTime;

    // Apply gravity effect (optional)
    mVelocityY += mGravity * deltaTime;
}

void CarPhysics::Accelerate(float amount)
{
    mAcceleration = amount * mMaxAcceleration;
}

void CarPhysics::Brake(float amount)
{
    mAcceleration = -amount * mMaxAcceleration;
}

void CarPhysics::Steer(float amount)
{
    // Handle steering, e.g., change direction of the car based on input
}

void CarPhysics::TakeDamage(float damage)
{
    mHealth -= damage;
    if (mHealth < 0) mHealth = 0;
    mTopSpeed = mMaxSpeed * (mHealth / 100.0f);
    mMaxAcceleration = mMaxAcceleration * (mHealth / 100.0f);
}

float CarPhysics::GetSpeed() const
{
    return mSpeed;
}

float CarPhysics::GetHealth() const
{
    return mHealth;
}

float CarPhysics::GetPositionX() const
{
    return mPositionX;
}

float CarPhysics::GetPositionY() const
{
    return mPositionY;
}
