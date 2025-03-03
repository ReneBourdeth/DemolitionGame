// ----------------------------------------------------------------
// Adapted by Will Briggs from the Learning OpenGL demo program for Assimp models
// 2024-06-15
// This is the Assimp-friendly version of Animation, used for animating models
// ----------------------------------------------------------------

#include "assimp/scene.h"
#include <assimp/postprocess.h>
#include <functional>
#include "AssimpActor.h"
#include "AssimpAnimation.h"

void AssimpAnimation::Load(const aiScene* scene, int which, AssimpActor* model)
{
	auto animation = scene->mAnimations[which];
	mDurationInTicks = float(animation->mDuration);
	m_TicksPerSecond = int(animation->mTicksPerSecond);
	  //Apparently the default is 25 ticks per second, but that wouldn't
	  // work so well with Madhav's models, so I let the default be 1.
	  //If it's not specified, the previous line should crash anyway. WSB
	aiMatrix4x4 globalTransformation = scene->mRootNode->mTransformation;
	globalTransformation = globalTransformation.Inverse();
	ReadHierarchyData(m_RootNode, scene->mRootNode);
	ReadMissingBones(animation, *model);

	//This code comes from ChatGPT:
	unsigned int numFrames = 0;
	for (unsigned int i = 0; i < animation->mNumChannels; ++i) 

	{
		aiNodeAnim* channel = animation->mChannels[i];
		numFrames = std::max(numFrames, channel->mNumPositionKeys);
		numFrames = std::max(numFrames, channel->mNumRotationKeys);
		numFrames = std::max(numFrames, channel->mNumScalingKeys);
	}
	//double totalTimeInSeconds = GetDurationInSeconds();
	//double frameLengthInSeconds = GetDurationInSeconds() / (numFrames-1);
	mFrameDurationInTicks = GetDurationInTicks() / (numFrames-1);
	//Should it be numFrames-1, as in Madhav (see the prev line here)? 
	//Unsure. WSB 2024-06-27. Changing it to numFrames has not visible result.
}

void Load(std::vector<BoneTransform>& bta, const std::string& name, int ID, const aiNodeAnim* channel, float& frameLength_)
{
	for (unsigned int positionIndex = 0; positionIndex < channel->mNumPositionKeys; ++positionIndex) {
		aiVector3D aiPosition = channel->mPositionKeys[positionIndex].mValue;
		aiQuaternion aiOrientation = channel->mRotationKeys[positionIndex].mValue;
		float posCurrTimeStamp = float(channel->mPositionKeys[positionIndex].mTime); //The current timeStamp
		float rotCurrTimeStamp = float(channel->mRotationKeys[positionIndex].mTime); //The current timeStamp
		float posPrevTimeStamp;
		float rotPrevTimeStamp;
		if (positionIndex > 0)
		{
			posPrevTimeStamp = float(channel->mPositionKeys[positionIndex - 1].mTime); //The previous timeStamp
			frameLength_ = posCurrTimeStamp - posPrevTimeStamp; //Get the difference 

			rotPrevTimeStamp = float(channel->mPositionKeys[positionIndex - 1].mTime); //The previous timeStamp
			frameLength_ = rotCurrTimeStamp - rotPrevTimeStamp; //Get the difference 
		}
		if (positionIndex == 1)
		{
			rotPrevTimeStamp = float(channel->mPositionKeys[positionIndex - 1].mTime); //The previous timeStamp
			frameLength_ = rotCurrTimeStamp - rotPrevTimeStamp;

		}
		BoneTransform bone1;
		bone1.mTranslation = GetGLMVec(aiPosition);
		bone1.mRotation = GetGLMQuat(aiOrientation);
		bone1.mName = name;
		bta.push_back(bone1);
	}
}

void AssimpAnimation::ReadHierarchyData(AssimpNodeData& dest, const aiNode* src)
{
	assert(src);

	dest.name = src->mName.data;
	dest.transformation = ToMatrix4(src->mTransformation);
	dest.childrenCount = src->mNumChildren;

	for (unsigned int i = 0; i < src->mNumChildren; i++)
	{
		AssimpNodeData newData;
		ReadHierarchyData(newData, src->mChildren[i]);
		dest.children.push_back(newData);
	}
}
void AssimpAnimation::ReadMissingBones(const aiAnimation* animation, AssimpActor& model)
{
	int size = animation->mNumChannels;

	auto& boneInfoMap = model.GetBoneInfoMap();//getting m_BoneInfoMap from Model class
	int& boneCount = model.GetBoneCount(); //getting the m_BoneCounter from Model class

	//reading channels(bones engaged in an animation and their keyframes)
	for (int i = 0; i < size; i++)
	{
		auto channel = animation->mChannels[i];
		std::string boneName = channel->mNodeName.data;

		if (boneInfoMap.find(boneName) == boneInfoMap.end())
		{
			boneInfoMap[boneName].id = boneCount;
			boneCount++;
		}
		std::string s(channel->mNodeName.data);

		std::vector<BoneTransform> b; ::Load(b, s, boneCount, channel, mFrameDurationInTicks);
		mTracks.push_back(b);
	}

	m_BoneInfoMap = boneInfoMap;
}

//This part relates to m_BoneInfoMap and is equivalent to GPSkeleton::GetBone

std::vector<BoneTransform>* AssimpAnimation::FindBone(const std::string& name)
{
	auto iter = std::find_if(mTracks.begin(), mTracks.end(),
		[&](const std::vector<BoneTransform>& Bone)
		{
			if (!Bone.empty())
				return Bone[0].mName == name;
			//every boneTransform in Bone shd have the same name, 
			// so pick one
			else
				return false;
			//but if the Bone is empty, it definitely isn't
			// the one we want
		}
	);
	if (iter == mTracks.end()) return nullptr;
	else return &(*iter);
}