// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "Animation.h"
#include <cmath>

BoneTransform Animation::GetBoneTransformAtTime(size_t boneIndex, float time) const
{
    if (boneIndex >= mTracks.size() || mTracks[boneIndex].empty())
    {
        //Return a transform if out of bounds or no track for the bone
        //Default BoneTransform
        return BoneTransform();
    }

    //Convert time to the specific ticks
    //I CHATGPT'd this line. here since I saw fmod in Animator, but didn't know what it
    //did. :/
    float ticks = fmod(time * m_TicksPerSecond, mDurationInTicks);
    //Calculate the frameIndex based on the ticks and frame duration
    size_t frameIndex = static_cast<size_t>(ticks / mFrameDurationInTicks);

    //Ensures we don't go out of bounds for our frameIndex
    frameIndex = std::min(frameIndex, mTracks[boneIndex].size() - 1);

    return mTracks[boneIndex][frameIndex];
}

std::vector<Matrix4> Animation::GenerateMatrixPalette(float timeInTicks) const
{
    std::vector<Matrix4> palette;
    palette.reserve(mTracks.size());

    //Just want to push back all of the boneTransforms from mTracks and return a matrix4 made with them. EZ PZ.
    for (size_t i = 0; i < mTracks.size(); ++i)
    {
        BoneTransform transform = GetBoneTransformAtTime(i, timeInTicks);
        palette.push_back(transform.ToMatrix());
    }

    return palette;
}