// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once

#include "BoneTransform.h"
#include <vector>
#include <string>

class Animation
{
	friend class SimpleManActor; //See SimpleManActor.h for why WSB
	friend class ArmyManActor; //Again, just because SimpleMan is, ArmyMan is.
public:
	size_t GetNumBones() const { return mTracks.size(); }
	float GetDurationInTicks() const { return mDurationInTicks; }
	float GetFrameDurationInTicks() const { return mFrameDurationInTicks; }	
	int   GetTicksPerSecond() const { return m_TicksPerSecond; }
	//WSB next access funcs are new. Are they used?
	float GetDurationInSeconds() const { return GetDurationInTicks() / GetTicksPerSecond(); }
	//CARSEN H. MENDOZA
	//Need a way to get a boneTransform at any particular moment.
	//This will give me a boneTransform at a particular point in time.
	//I haven't gotten a chance to test if they actually work, but as far as I can see, there's no reason it shouldn't.
	//I'll leave them here for now, but I'm shifting focus to AssimpAnimator::ComputeMatrixPalette.
	BoneTransform GetBoneTransformAtTime(size_t boneIndex, float time) const;
	//CARSEN MENDOZA -- Asked chatGPT how I should get a Matrix4 akin to mPalette from the boneTransform
	//to use for blending and the outline it gave me didn't seem too hard. 
	std::vector<Matrix4> GenerateMatrixPalette(float timeInTicks) const;


protected:
	// Duration of the animation in ticks
	float mDurationInTicks;
	// Duration of each frame in the animation
	float mFrameDurationInTicks;
	int m_TicksPerSecond = 1;
	// Transform information for each frame on the track
	// Each index in the outer vector is a bone, inner vector
	// is a frame
	std::vector<std::vector<BoneTransform>> mTracks;
};


