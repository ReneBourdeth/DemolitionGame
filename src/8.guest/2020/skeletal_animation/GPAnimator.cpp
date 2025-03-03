// ----------------------------------------------------------------
// Adapted by Will Briggs from the Assimp library tester program I'm using
// 2024-06-15
// But its ComputeMatrixPalette is from Madhav
// This hold things needed for animation that are held in common 
// between all the SkeletalMeshComponents. Maybe I should just them in the Animation?
// Maybe, but for now I'll leave them here in keeping w Assimp tester program
// ----------------------------------------------------------------

#include "GPAnimator.h"
#include "GPSkeleton.h"
#include "GPAnimation.h"

GPAnimator::GPAnimator(GPAnimation* animation, 
	const class GPSkeleton* skeleton, float playRate) :
	Animator (animation, playRate)
	, mSkeleton(skeleton) 
{
}

void GPAnimator::ComputeMatrixPalette()
{
	if (!mAnimation) return;
	if (!mSkeleton)  return;

	const std::vector<Matrix4>& globalInvBindPoses = mSkeleton->GetGlobalInvBindPoses();
	std::vector<Matrix4> currentPoses;
	((GPAnimation*) mAnimation)->GetGlobalPoseAtTime(currentPoses, mSkeleton, GetAnimTime());

	// Setup the palette for each bone
	for (size_t i = 0; i < mSkeleton->GetNumBones(); i++)
	{
		// Global inverse bind pose matrix times current pose matrix
		mPalette[i] = globalInvBindPoses[i] * currentPoses[i];
	}
}
