// ----------------------------------------------------------------
// Adapted by Will Briggs from the Assimp library tester program I'm using
// 2024-06-15
// This holds things needed for animation that are held in common 
// between all the SkeletalMeshComponents and use Assimp. 
// //Maybe I should just them put in the Animation?
// Maybe, but for now I'll leave them here in keeping w Assimp tester program
// ----------------------------------------------------------------

#include "AssimpAnimator.h"
#include "AssimpAnimation.h"
#include "Animator.h"

//Included for debugging purposes.
#include <iostream>

AssimpAnimator::AssimpAnimator(Animation* animation) :
	Animator(animation)
{
}

void AssimpAnimator::ComputeMatrixPalette()
{
	ComputeMatrixPalette(&((AssimpAnimation*) mAnimation)->GetRootNode(), Matrix4::Identity);
}

void AssimpAnimator::ComputeMatrixPalette(const AssimpNodeData* node, const Matrix4& parentTransform)
{
    std::string nodeName = node->name;
    Matrix4 nodeTransform = node->transformation;

    // Retrieve bone transforms for current and previous animations
    std::vector<BoneTransform>* currentBones = ((AssimpAnimation*)mAnimation)->FindBone(nodeName);
    std::vector<BoneTransform>* prevBones = mPrevAnimation ? ((AssimpAnimation*)mPrevAnimation)->FindBone(nodeName) : nullptr;

    BoneTransform interpolatedBone;

    if (currentBones)
    {
        BoneTransform currentBoneTransform;
        BoneTransform prevBoneTransform;

        // Calculate the transform for the current animation
        unsigned int p0Index = (unsigned int)(GetAnimTime() / mAnimation->GetFrameDurationInTicks()) % currentBones->size();
        unsigned int p1Index = (p0Index + 1) % currentBones->size();

        //if (p0Index + 1 >= currentBones->size() && (currentBones->size() > 35))
        //    std::cout << p0Index << " - " << p1Index << std::endl;
        
        float scaleFactor = ComputeScaleFactor(p0Index, p1Index, currentBones->size());
        currentBoneTransform = BoneTransform::Interpolate((*currentBones)[p0Index], (*currentBones)[p1Index], scaleFactor);
        
        // Calculate the transform for the previous animation, if blending
        if (prevBones)
        {
            unsigned int prevP0Index = (unsigned int)(GetAnimTime() / mPrevAnimation->GetFrameDurationInTicks()) % prevBones->size();
            unsigned int prevP1Index = (prevP0Index + 1) % prevBones->size();
            float prevScaleFactor = ComputeScaleFactor(prevP0Index, prevP1Index, prevBones->size()); // was currentBones->size());

            prevBoneTransform = BoneTransform::Interpolate((*prevBones)[prevP0Index], (*prevBones)[prevP1Index], prevScaleFactor);

            // Interpolate between current and previous transforms
            float blendFactor = mBlendTime / mBlendDuration;
            interpolatedBone = BoneTransform::Interpolate(prevBoneTransform, currentBoneTransform, blendFactor);
        }
        else
        {
            // No previous animation, just use the current animation
            interpolatedBone = currentBoneTransform;
        }

        // Convert the interpolated bone transform to a matrix
        nodeTransform = interpolatedBone.ToMatrix();
    }

    Matrix4 globalTransformation = nodeTransform * parentTransform;

    auto boneInfoMap = ((AssimpAnimation*)mAnimation)->GetBoneIDMap();
    if (boneInfoMap.find(nodeName) != boneInfoMap.end())
    {
        int index = boneInfoMap[nodeName].id;
        mPalette[index] = boneInfoMap[nodeName].offset * globalTransformation;
    }

    for (int i = 0; i < node->childrenCount; i++)
        ComputeMatrixPalette(&node->children[i], globalTransformation);
}

//Find the part of num that remains after dividing by divisor.
//It's like % but for floats
inline float floatModulus(float num, float divisor) {    return num - int(num / divisor) * divisor; }

// Helper function to calculate the scale factor
float AssimpAnimator::ComputeScaleFactor(unsigned int p0Index, unsigned int p1Index, unsigned int numBones)
{
    float midWayLength = GetAnimTime() - p0Index * mAnimation->GetFrameDurationInTicks();
    midWayLength = floatModulus (midWayLength, numBones*mAnimation->GetFrameDurationInTicks());
        //Restore these asserts if debugging
    //assert(numBones > 1);                                                     //Or why are we doing interpolation anyway?
    //assert((p0Index == numBones-1 && p1Index == 0) || p0Index + 1 == p1Index);//Either p1 immed follows p0, or wraps arnd to 0 at animation end
    //assert(midWayLength / mAnimation->GetFrameDurationInTicks() < 1.0);
    return midWayLength / mAnimation->GetFrameDurationInTicks();
}

/*
* NEXT TO NEXT TO OLDEST VERSION
// Helper function to calculate the scale factor
float AssimpAnimator::ComputeScaleFactor(unsigned int p0Index, unsigned int p1Index, unsigned int numBones)
{
    float midWayLength = GetAnimTime() - p0Index * mAnimation->GetFrameDurationInTicks();
    midWayLength = floatModulus (midWayLength, numBones*mAnimation->GetFrameDurationInTicks());
    float framesDiff = p1Index * mAnimation->GetFrameDurationInTicks() - p0Index * mAnimation->GetFrameDurationInTicks();
    //assert(p0Index > p1Index || p0Index + 1 == p1Index); //WSB 2024-12-13 just guessing p1Index is usually p0Index+1
    assert(p0Index + 1 != p1Index || midWayLength / framesDiff < 1.0);
    return midWayLength / framesDiff;
}
*/

/*
* NEXT TO OLDEST VERSION. This is actually good enough, but I think we can make another fix
// Helper function to calculate the scale factor
float AssimpAnimator::ComputeScaleFactor(unsigned int p0Index, unsigned int p1Index, unsigned int numBones)
{
    float midWayLength = GetAnimTime() - p0Index * mAnimation->GetFrameDurationInTicks();
    midWayLength = floatModulus (midWayLength, numBones);
    float framesDiff = p1Index * mAnimation->GetFrameDurationInTicks() - p0Index * mAnimation->GetFrameDurationInTicks();
    //assert(p0Index > p1Index || p0Index + 1 == p1Index); //WSB 2024-12-13 just guessing p1Index is usually p0Index+1
    //assert(p0Index + 1 != p1Index || midWayLength / framesDiff < 1.0);
    return midWayLength / framesDiff;
}
*/

/*
* OLD VERSION. It has a glitch in it when we wrap around

// Helper function to calculate the scale factor
float AssimpAnimator::ComputeScaleFactor(unsigned int p0Index, unsigned int p1Index, unsigned int numBones)
{
    float midWayLength = GetAnimTime() - p0Index * mAnimation->GetFrameDurationInTicks();
    //midWayLength = floatModulus (midWayLength, numBones);
    float framesDiff = p1Index * mAnimation->GetFrameDurationInTicks() - p0Index * mAnimation->GetFrameDurationInTicks();
    //assert(p0Index > p1Index || p0Index + 1 == p1Index); //WSB 2024-12-13 just guessing p1Index is usually p0Index+1
    //assert(p0Index + 1 != p1Index || midWayLength / framesDiff < 1.0);
    return midWayLength / framesDiff;
}

*/