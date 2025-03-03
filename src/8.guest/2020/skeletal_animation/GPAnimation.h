// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once

#include "Animation.h"

class GPAnimation: public Animation
{
public:
	bool Load(const std::string& fileName);

	size_t GetNumFrames() const { return mNumFrames; }

	// Fills the provided vector with the global (current) pose matrices for each
	// bone at the specified time in the animation. It is expected that the time
	// is >= 0.0f and <= mDuration
	void GetGlobalPoseAtTime(std::vector<Matrix4>& outPoses, const class GPSkeleton* inSkeleton, float inTime) const;
private:
	// Number of frames in the animation
	size_t mNumFrames;
};


