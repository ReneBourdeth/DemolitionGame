///*
//================================================
//CPUActor which inherits from CarActor
//
//Implemented by Anand-Ochir Amartuvshin
//================================================
//*/
//#pragma once
//#include "CarActor.h"
//#include "CarCamera.h"
//
//class CPUActor : public CarActor
//{
//public:
//    CPUActor(class Game* game);
//
//    virtual void UpdateActor(float deltaTime) override;
//    void SetTargetPosition(const Vector3& target);
//    void DecideNewTarget();
//
//private:
//    Vector3 mTargetPosition;
//    float mDecisionTimer;
//    float mMaxDecisionTime;
//    bool mHasTarget;
//
//    // Detection radius for finding targets
//    static constexpr float DETECTION_RADIUS = 10.0f;
//
//    //Helper functions for bot's decision
//    void UpdateMovement(float deltaTime);
//    //void DecideNewTarget();
//};