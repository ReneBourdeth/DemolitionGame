// ----------------------------------------------------------------
// Adapted by Will Briggs from the Assimp library tester program I'm using
// 2024-06-15
// This holds things needed for animation that are held in common 
// between all the SkeletalMeshComponents and use Assimp. 
// //Maybe I should just them put in the Animation?
// Maybe, but for now I'll leave them here in keeping w Assimp tester program
// ----------------------------------------------------------------

#pragma once

#include "Animator.h"

class AssimpAnimator : public Animator
{
public:
	AssimpAnimator(class Animation*);
	void ComputeMatrixPalette() override;
	void ComputeMatrixPalette(const struct AssimpNodeData* node, const Matrix4& parentTransform);
	
private:
	//Needed a helper function for changes to ComputeMatrixPalette
	float ComputeScaleFactor(unsigned int p0Index, unsigned int p1Index, unsigned int numBones);
};