// ----------------------------------------------------------------
// Adapted by Will Briggs from the Learning OpenGL demo program for Assimp models
// 2024-06-15
// This is the Assimp-friendly version of Animation, used for animating models
// ----------------------------------------------------------------

#pragma once

#include "Animation.h"
#include <map>

struct AssimpNodeData
{
	Matrix4 transformation;
	std::string name;
	int childrenCount;
	std::vector<AssimpNodeData> children;
};

//WSB: straight from assimp demo program
struct BoneInfo
{
	/*id is index in finalBoneMatrices*/
	int id;

	/*offset matrix transforms vertex from model space to bone space*/
	Matrix4 offset;

};

class AssimpAnimation : public Animation
{
public:
	void Load(const struct aiScene* scene, int which, class AssimpActor* model);

	const AssimpNodeData& GetRootNode() const { return m_RootNode; }

	std::vector<BoneTransform>* FindBone(const std::string& name);
	const std::map<std::string, BoneInfo>& GetBoneIDMap() const
	{
		return m_BoneInfoMap;
	}
private:
	void ReadMissingBones(const aiAnimation* animation, class AssimpActor& model);
	void ReadHierarchyData(AssimpNodeData& dest, const aiNode* src);

	AssimpNodeData m_RootNode;

	//Everything related to m_BoneInfoMap, including CalculateBoneTransforms
	// should really go into an AssimpSkeleton class. Maybe later.
	//It won't gain us much because the way you interact with the class
	// will be different from GPSkeleton (FindBone(string) not GetBone(int))
	//WSB 2024-06015
	std::map<std::string, BoneInfo> m_BoneInfoMap;
};

