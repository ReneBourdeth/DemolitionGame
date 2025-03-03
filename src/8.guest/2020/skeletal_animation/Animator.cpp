// ----------------------------------------------------------------
// Adapted by Will Briggs from the Assimp library tester program I'm using
// 2024-06-15
// This hold things needed for animation that are held in common 
// between all the SkeletalMeshComponents. Maybe I should just them in the Animation?
// Maybe, but for now I'll leave them here in keeping w Assimp tester program
// ----------------------------------------------------------------

#include "Animator.h"
#include "Animation.h"
#include "GPSkeleton.h" //put MAX_SKELETON_BONES elsewhere and dump this #include WSB 2024-06-15

Animator::Animator(Animation* animation, float playRate) :
	mAnimation(animation)
	, mAnimTime(0.0f)
	, mAnimPlayRate(playRate)
{
	mPalette.reserve(MAX_SKELETON_BONES);

	for (int i = 0; i < MAX_SKELETON_BONES; i++)
		mPalette.push_back(Matrix4::Identity);
}

//If we're going to be blending when updating the animation, we're going to have to implement something to remember the previous animation.
//SetAnimation will handle that for me so Update can just worry about incrementing the blend time and computing matrix palette (we're gonna have to
//change that too).
void Animator::UpdateAnimation(float dt)
{
	if (mAnimation)
    {
        // Update the animation time for the current animation
        mAnimTime += mAnimation->GetTicksPerSecond() * mAnimPlayRate * dt;
        mAnimTime = fmod(mAnimTime, mAnimation->GetDurationInTicks());

        //If blending (AKA, we have a previous Animation, increment the blend time
        if (mPrevAnimation && mBlendTime < mBlendDuration)
        {
            mBlendTime += dt;
            if (mBlendTime >= mBlendDuration)
            {
                //Blending done, clear the previous animation so we don't get an infinite blending loop.
                mPrevAnimation = nullptr;
            }
        }

        //Recompute the matrix palette for the current frame
        ComputeMatrixPalette();
    }
}

void Animator::PlayAnimation(Animation* anim, float playRate)
{
	mAnimPlayRate = playRate;
	SetAnimation(anim);
}

//So, it's clear to me that setAnimation is going to basically signal a swap in animation. Before we switch the animation.
//For some reason (IDK WHY) it seems like only SOME animation switches initiate blending. CARSEN H. MENDOZA
void Animator::SetAnimation(Animation* anim)
{
    //Check that we're changing animations (we probably are, but still.
	if (anim != mAnimation)
	{
        //Store the previous animation
		mPrevAnimation = mAnimation;     
        //Reset blend time to 0 to start blending in UpdateAnimation()
		mBlendTime = 0.0f;            
        //OGLDev says somewhere between 0.1 and 0.5 is usually good... lets try this.
		mBlendDuration = 0.3f;
        //Finally, set the new animation
        mAnimation = anim;
	}
}
