// ----------------------------------------------------------------
// Adapted by Will Briggs from the Assimp library tester program I'm using
// 2024-06-15
// This hold things needed for animation that are held in common 
// between all the SkeletalMeshComponents. Maybe I should just them in the Animation?
// Maybe, but for now I'll leave them here in keeping w Assimp tester program
// ----------------------------------------------------------------

#pragma once

#include "Animator.h"

class GPAnimator: public Animator
{
public:
	GPAnimator(class GPAnimation* animation, const class GPSkeleton* skeleton, float playRate = 1.0f);

	void ComputeMatrixPalette();
private:
	const class GPSkeleton* mSkeleton = nullptr;
};
