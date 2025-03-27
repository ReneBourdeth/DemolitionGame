#pragma once

class CarPhysics
{
public:
    // Constructor with car properties like max speed, max acceleration, and health
    CarPhysics(float maxSpeed, float maxAcceleration, float maxHealth);

    // Update the car's physics (handling movement, gravity, etc.)
    void Update(float deltaTime);

    // Input handling
    void Accelerate(float amount);
    void Brake(float amount);
    void Steer(float amount);

    // Health and damage management
    void TakeDamage(float damage);

    // Getters for car properties
    float GetSpeed() const;
    float GetHealth() const;
    float GetPositionX() const;
    float GetPositionY() const;

private:
    // Car properties
    float mMaxSpeed;
    float mMaxAcceleration;
    float mHealth;
    float mTopSpeed;
    float mAcceleration;
    float mSpeed;
    float mFriction;

    // Position and velocity (simplified to scalar values)
    float mPositionX;
    float mPositionY;
    float mVelocityX;
    float mVelocityY;

    // Gravity effect (optional, you can add vertical movement if needed)
    float mGravity;
};
