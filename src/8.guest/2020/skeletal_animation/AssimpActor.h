// ----------------------------------------------------------------
// Written by Will Briggs 
// 2023-3-7
// This supports scenery (or characters, if they aren't supposed to move)
// To make it move, add a MoveComponent
// ----------------------------------------------------------------

#pragma once

#include <vector>
#include "Actor.h"

#include "Shader.h"
#include <map>
#include "MeshComponent.h"
#include "AssimpVertex.h"
#include "AssimpAnimator.h"
#include "AssimpAnimation.h"

class Game;

class AssimpActor : public Actor
{
	friend class SimpleManActor; //See SimpleManActor.h for why
	friend class ArmyManActor; //Added just like SimpleManActor.
public:
	AssimpActor(::Game* game, const char* modelFileName, float specular = 100.0f, const char* textureFileName=nullptr);
	AssimpActor(const AssimpActor&) = delete;
	~AssimpActor() { delete mAnimator; for (auto& i : mAnimations) delete i; }


	// Virtual method for input handling 12/4-5 Carsen Mendoza.
	//As per Brigg's email, ArmyManActor::ActorInput should be moved to AssimpActor as a virtual function so that we can override it if we want.
	virtual void ActorInput(const uint8_t* keys);
	auto& GetBoneInfoMap() { return m_BoneInfoMap; }
	int&  GetBoneCount  () { return m_BoneCounter; }
	int   GetNumAnimations() const { return mAnimations.size();}
	int   GetCurrentAnimationIndex() const { return mCurrentAnimation;}
	void  SetCurrentAnimationIndex(int i) { assert(i < GetNumAnimations()); mCurrentAnimation = i; }
	void  PlayAnimation(int which, float playRate);
	void UpdateActor(float dt) override
	{ 
		if (mAnimator) mAnimator->UpdateAnimation(dt);
	}
protected:
	class AssimpAnimator*  mAnimator  = nullptr;
private:
	std::vector<class Animation*> mAnimations;
	int mCurrentAnimation = 0;
	//WSB 2024-3-1 I don't really need this, but for debugging it'll be nice to have it all here in one place
	// rather than only in Renderer's collection
	std::vector<MeshComponent*> meshComponents_;

	std::string directory;

	void Load(const aiScene* scene, const std::string& path, class Texture* t, bool hasAnimations);

	// checks all material textures of a given type and loads the textures if they're not loaded yet.
	// the required info is returned as a Texture struct.
	void processNode(aiNode* node, const aiScene* scene, const char* filename, Texture* t, bool hasAnimation);
	MeshComponent* processMesh(aiMesh* mesh, const aiScene* scene, const char* fName, Texture* t, bool hasAnimation);
	void ExtractBoneWeightForVertices(std::vector<struct AssimpVertex>& vertices, aiMesh* mesh, const aiScene* scene);

	std::map<std::string, BoneInfo> m_BoneInfoMap;
	int m_BoneCounter = 0;

	float mSpecular_; // Used for specular for all those MeshComponents
};
