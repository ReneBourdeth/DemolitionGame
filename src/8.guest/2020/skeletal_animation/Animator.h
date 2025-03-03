// ----------------------------------------------------------------
// Adapted by Will Briggs from the Assimp library tester program I'm using
// 2024-06-15
// This hold things needed for animation that are held in common 
// between all the SkeletalMeshComponents. Maybe I should just them in the Animation?
// Maybe, but for now I'll leave them here in keeping w Assimp tester program
// ----------------------------------------------------------------

#pragma once

#include <map>
#include <vector>
#include "Math.h"

class Animator
{
public:
	Animator(class Animation* animation, float playRate = 1.0f);

	virtual void ComputeMatrixPalette()=0;
	void UpdateAnimation(float dt);
	void PlayAnimation(class Animation* anim, float playRate = 1.0f);
	void SetPlayRate(float pr) { mAnimPlayRate = pr; } //WSB 2024-06-14 Should we ComputeMatrixPalette?
	void SetAnimation(class Animation* anim);
	const std::vector<Matrix4>& GetMatrixPalette() { return mPalette; }
	float GetAnimTime() const { return mAnimTime; }

	//Stuff for Blending - CARSEN H. MENDOZA
	float mBlendTime;
	float mBlendDuration;

protected:
	std::vector<Matrix4> mPalette;
	class Animation* mAnimation = nullptr;
	//A previous animation we can store to let us blend between it and the new one.
	class Animation* mPrevAnimation = nullptr;

private:
	float mAnimPlayRate;
	float mAnimTime;
};
