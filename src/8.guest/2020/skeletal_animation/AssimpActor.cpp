// ----------------------------------------------------------------
// Written by Will Briggs, Greg Kopack, and whoever wrote the Assimp library tester program I'm using
//   see if I can track down a name!
// 2023-3-8
// This supports scenery or animated characters
// To make it move in the world, add a MoveComponent
// ----------------------------------------------------------------

#include <assimp/cimport.h>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include "Game.h"
#include "SkeletalMeshComponent.h"
#include "AssimpVertex.h"
#include "Texture.h"
#include "AssimpActor.h"
#include "AssimpAnimation.h"
#include "Renderer.h"
#include "VertexArray.h"
#include <string>
#include <iostream> //WSB this could be dumped and we could use SDL_Log. Let's do that.

std::vector<Texture*> loadMaterialTextures(Game* game, const std::string& directory, aiMaterial* mat, aiTextureType type, const std::string& typeName);

void AssimpActor::PlayAnimation(int which, float playRate)
{
	assert(which < GetNumAnimations() && mAnimator);
	mAnimator->PlayAnimation(mAnimations[mCurrentAnimation = which], playRate);
}

AssimpActor::AssimpActor(::Game* game, const char* modelFileName, float specular, const char* textureFileName)
	: Actor(game)
	, mSpecular_(specular)
{
	Texture* texture = nullptr;
	if (textureFileName) 
	{ 
		texture = new Texture; 
		texture = game->GetRenderer()->GetTexture(textureFileName);
		if (texture == nullptr)
			// If it's still null, just use the default texture
			texture = game->GetRenderer()->GetTexture("Assets/Default.png");
	}
	Assimp::Importer importer; //WSB Prolly move this code into Load
	const aiScene* scene = importer.ReadFile(modelFileName, aiProcess_Triangulate | aiProcess_GenSmoothNormals | aiProcess_CalcTangentSpace);
	assert(scene && scene->mRootNode); 
	bool hasAnimations = scene->mNumAnimations > 0;
	Load(scene, modelFileName, texture, hasAnimations);

	if (!hasAnimations) return;

	for (unsigned int i = 0; i < scene->mNumAnimations; ++i)
	{
		auto foo = new AssimpAnimation; foo->Load(scene, i,  this);
		mAnimations.emplace_back(foo);
	}
	//WSB: Did we ever delete this? Fix this.
	mAnimator = new AssimpAnimator(mAnimations[0]);
	for (auto mc : meshComponents_) ((SkeletalMeshComponent*)mc)->SetAnimator(mAnimator);
	//if you leave off the previous line, you'll get a crash. WSB 2024-06-14
	// Can we automate it?
	//One way: eliminate SKC::mAnimator and have it use mOwner->mAnimator
}

// This loads a model using the assimp library for use with Madhav's code.
// It does NOT load the texture -- that has to be already done.
void AssimpActor::Load(const aiScene* scene, const std::string& path, Texture* t, bool hasAnimations)
{
	// retrieve the directory path of the filepath
	directory = path.substr(0, path.find_last_of('/'));
	
	//2023-03-24 WSB
	//Madhav has Renderer::mMeshes, an unordered map of Mesh* keyed on filename. Each key in an unordered map is unique.
	// Each Assimp file may have multiple meshes per file, so I can't use this scheme.
	// If I just ignore it, I don't have a way of ensuring a model isn't loaded multiple times, which can be very slow.
	// If I just use Madhav's Render::mMeshes, I can only note one Mesh* per file (as keys are unique), so I still must reload.
	// If I make my own, I can do that, but it seems clunky.
	// My thought at the moment is to make mMeshes into a multimap so it can have repeated keys
	// of Madhav's code), have my own list of meshes, or I can just put an entry in mMeshes for each Assimp file (NOT
	// each mesh in it). This presumes that the Mesh* in the map isn't actually used for anything, which seems to be true.
	// So I will add an entry into Renderer::mMeshes for each Assimp file, a pair <filename, nullptr> (see end of this function)
	// Then I can check, as Madhav does, to be sure I don't load the same file twice, right here:

	auto& existingMeshes = GetGame()->GetRenderer()->mMeshes;
	auto fName = path.c_str();
	if (existingMeshes.find(fName) != existingMeshes.end()) //If we've already loaded this file
	{
		for (auto i = existingMeshes.lower_bound(fName);
			i != existingMeshes.upper_bound(fName);
			++i)
		{
			//WSB 6-21-2024 Hasn't been tested with Skeletal; fix this
			MeshComponent* mc;
			if (hasAnimations)
				mc = new SkeletalMeshComponent(this);
			else
				mc = new MeshComponent(this);
			mc->SetMesh(i->second);
			meshComponents_.push_back(mc);
		}

		return;
	}
	
	// process ASSIMP's root node recursively
	processNode(scene->mRootNode, scene, path.c_str(), t, hasAnimations);
}

// processes a node in a recursive fashion. Processes each individual mesh located at the node and repeats this process on its children nodes (if any).
void AssimpActor::processNode(aiNode* node, const aiScene* scene, const char* filename, Texture* t, bool hasAnimation)
{
	// process each mesh located at the current node
	for (unsigned int i = 0; i < node->mNumMeshes; i++)
	{
		// the node object only contains indices to index the actual objects in the scene. 
		// the scene contains all the data, node is just to keep stuff organized (like relations between nodes).
		aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
		meshComponents_.push_back(processMesh(mesh, scene, filename, t, hasAnimation));
	}
	// after we've processed all of the meshes (if any) we then recursively process each of the children nodes
	for (unsigned int i = 0; i < node->mNumChildren; i++)
	{
		processNode(node->mChildren[i], scene, filename, t, hasAnimation);
	}
}

void SetVertexBoneDataToDefault(AssimpVertex& vertex)
{
	for (int i = 0; i < MAX_BONE_INFLUENCE; i++)
	{
		vertex.m_BoneIDs[i] = -1;
		vertex.m_Weights[i] = 0;
	}
}

MeshComponent* AssimpActor::processMesh(aiMesh* mesh, const aiScene* scene, const char* filename, Texture* t, bool hasAnimations)
{
	Mesh* newMesh = new Mesh; 
	
	std::vector<AssimpVertex> vertices;
	std::vector<unsigned int> indices;

	newMesh->mShaderName = "BasicMesh"; //WSB 2024-06-11 Is this used for anything?

	newMesh->mSpecPower = 100.0;

	// Load in the vertices
	vertices.reserve(mesh->mNumVertices);

	newMesh->mRadius = 0.0f;

	for (unsigned int i = 0; i < mesh->mNumVertices; i++)
	{
		aiVector3D vert = mesh->mVertices[i];
		aiVector3D norm = mesh->mNormals[i];
		aiVector3D uv(0.f, 0.f, 0.f);
		if (mesh->mTextureCoords[0]) //if there ARE texture coords
			uv = mesh->mTextureCoords[0][i]; //WSB 2023-02-21 Is there possibly a z component? Why use a 3d vector?

		//Keep mRadius and mBox updated: for each new vertex, if this one's further out, remember it
		Vector3 pos(vert[0], vert[1], vert[2]);
		newMesh->mRadius = Math::Max(newMesh->mRadius, pos.LengthSq());
		newMesh->mBox.UpdateMinMax(pos);
				
		AssimpVertex mv;
		SetVertexBoneDataToDefault(mv);

		mv.p1.f = vert[0]; mv.p2.f = vert[1]; mv.p3.f = vert[2];
		mv.n1.f = norm[0]; mv.n2.f = norm[1]; mv.n3.f = norm[2];
		mv.t1.f = uv[0]; mv.t2.f = -uv[1];

		//I think the subsequent fields will be set by a function below
		vertices.push_back(mv);
	}

	// We were computing length squared earlier
	newMesh->mRadius = Math::Sqrt(newMesh->mRadius);

	for (unsigned int i = 0; i < mesh->mNumFaces; i++)
	{
		aiFace face = mesh->mFaces[i];
		for (unsigned int j = 0; j < face.mNumIndices; j++)
			indices.push_back(face.mIndices[j]);
	}

	//Associate the loaded texture
	if (t) newMesh->mTextures.emplace_back(t); //If one was sent in, just use it.
	else
	{
		//This is where i will put stuff about loading textures. 2023-03-16 WSB
		//It is from LearnOpenGL

		//// process materials	
		aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];

		//WSB 2024-06-11: The next comment doesn't seem to be true:
		// those names aren't used! Do we care? IDK.
		// 
		// we assume a convention for sampler names in the shaders. Each diffuse texture should be named
		// as 'texture_diffuseN' where N is a sequential number ranging from 1 to MAX_SAMPLER_NUMBER. 
		// Same applies to other texture as the following list summarizes:
		// diffuse: texture_diffuseN
		// specular: texture_specularN
		// normal: texture_normalN

		std::vector<Texture*> diffuseMaps = loadMaterialTextures(GetGame(), directory, material, aiTextureType_DIFFUSE, "texture_diffuse");
		newMesh->mTextures.insert(newMesh->mTextures.end(), diffuseMaps.begin(), diffuseMaps.end());
		std::vector<Texture*> specularMaps = loadMaterialTextures(GetGame(), directory, material, aiTextureType_SPECULAR, "texture_specular");
		newMesh->mTextures.insert(newMesh->mTextures.end(), specularMaps.begin(), specularMaps.end());
		std::vector<Texture*> normalMaps = loadMaterialTextures(GetGame(), directory, material, aiTextureType_HEIGHT, "texture_normal");
		newMesh->mTextures.insert(newMesh->mTextures.end(), normalMaps.begin(), normalMaps.end());
		std::vector<Texture*> heightMaps = loadMaterialTextures(GetGame(), directory, material, aiTextureType_AMBIENT, "texture_height");
		newMesh->mTextures.insert(newMesh->mTextures.end(), heightMaps.begin(), heightMaps.end());

		//If no texture was sent in AND the file doesn't know about any, use the default.
		if (diffuseMaps.size() + specularMaps.size() + normalMaps.size() + heightMaps.size() == 0)
		{
			Texture* t = GetGame()->GetRenderer()->GetTexture("Assets/Default.png");
			newMesh->mTextures.emplace_back(t);
		}
		assert(newMesh->mTextures.size());
	}
	//WSB 2023-02-21: aren't we supposed to have an mBox?

	ExtractBoneWeightForVertices(vertices, mesh, scene);

	// Set the vertex layout/size based on the format in the file
	VertexArray::Layout layout;
	if (hasAnimations)
		layout = VertexArray::PosNormSkinTex;
	else layout = VertexArray::PosNormTex;

	// Now create a vertex array
	newMesh->mVertexArray = new VertexArray(
		vertices.data(), static_cast<unsigned>(vertices.size()),
		layout, indices.data(), static_cast<unsigned>(indices.size()));
	
	newMesh->setSpecular(mSpecular_);
	GetGame()->GetRenderer()->mMeshes.emplace(filename, newMesh);

	MeshComponent* mc;
	if (hasAnimations)
		mc = new SkeletalMeshComponent(this);
	else mc = new MeshComponent(this);

	mc->SetMesh(newMesh);
	//WSB 2024-01-10: will the default argument of MeshComponent's ctor always be right?
	// It doesn't make sense: these ARE skeletal models!
	return mc;
}

void SetVertexBoneData(AssimpVertex& vertex, unsigned int boneID, float weight)
{
	//WSB: We are not guaranteed that there will be 254 or fewer bones.
	// It's unlikely. If it happens, we need to be sure not to overrun
	// our bone indices, which must fit into a single byte (and 255 means "no bone")

	static bool isBoneIDTooLarge = false;
	if (boneID > 254)
	{
		if (!isBoneIDTooLarge)
		{
			SDL_Log("Error loading Assimp model: more than 254 bones not supported.\n");
			isBoneIDTooLarge = true;
		}
		boneID = -1;
	}

	for (int i = 0; i < MAX_BONE_INFLUENCE; ++i)
	{
		if (vertex.m_BoneIDs[i] < 0)
		{
			vertex.m_Weights[i] = int(weight * MAX_WEIGHT);
			vertex.m_BoneIDs[i] = boneID;
			break;
		}
	}
}

void AssimpActor::ExtractBoneWeightForVertices(std::vector<AssimpVertex>& vertices, 
	aiMesh* mesh, const aiScene* scene)
{
	auto& boneInfoMap = m_BoneInfoMap;
	int& boneCount = m_BoneCounter;

	for (unsigned int boneIndex = 0; boneIndex < mesh->mNumBones; ++boneIndex)
	{
		int boneID = -1;
		std::string boneName = mesh->mBones[boneIndex]->mName.C_Str();
		if (boneInfoMap.find(boneName) == boneInfoMap.end())
		{
			BoneInfo newBoneInfo;
			newBoneInfo.id = boneCount;
			newBoneInfo.offset = ToMatrix4(mesh->mBones[boneIndex]->mOffsetMatrix);
			boneInfoMap[boneName] = newBoneInfo;
			boneID = boneCount;
			boneCount++;
		}
		else
		{
			boneID = boneInfoMap[boneName].id;
		}
		assert(boneID != -1);
		auto weights = mesh->mBones[boneIndex]->mWeights;
		int numWeights = mesh->mBones[boneIndex]->mNumWeights;

		for (int weightIndex = 0; weightIndex < numWeights; ++weightIndex)
		{
			unsigned int vertexId = weights[weightIndex].mVertexId;
			float weight = weights[weightIndex].mWeight;
			assert(vertexId <= vertices.size());
			SetVertexBoneData(vertices[vertexId], boneID, weight);
		}
	}
}

//WSB: this is imported from LearnOpenGL
// checks all material textures of a given type and loads the textures if they're not loaded yet.
 // the required info is returned as a Texture struct.
//2023-03-16 It is not currently used.
std::vector<Texture*> loadMaterialTextures(Game* game, const std::string& directory, aiMaterial* mat, aiTextureType type, const std::string& typeName)
{
	std::vector<Texture*> textures;

	for (unsigned int i = 0; i < mat->GetTextureCount(type); i++)
	{
		aiString path;
		mat->GetTexture(type, i, &path);
		// check if texture was loaded before and if so, continue to next iteration: skip loading a new texture
		std::string filename = directory + '/' + std::string(path.C_Str());

		Texture* t = game->GetRenderer()->GetTexture(filename);
		if (t) textures.emplace_back(t); //If loading didn't work, don't use this texture.
	}

	return textures;
}

void AssimpActor::ActorInput(const uint8_t* keys) {
	//Ripped from my work from ArmyManActor EZPZ!
	int currentAnimationIndex = GetCurrentAnimationIndex();

	for (int j = 0; j < 12; ++j) {
		if (keys[SDL_SCANCODE_F1 + j]) { // Check each key F1-F12
			if (j < GetNumAnimations() && currentAnimationIndex != j) {
				currentAnimationIndex = j;
				SetCurrentAnimationIndex(currentAnimationIndex);
				if (mAnimator) {
					mAnimator->PlayAnimation(mAnimations[currentAnimationIndex]);
				}
			}
		}
	}
}