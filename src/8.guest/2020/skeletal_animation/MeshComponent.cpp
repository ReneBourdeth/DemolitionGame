// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "MeshComponent.h"
#include "Shader.h"
#include "Mesh.h"
#include "Actor.h"
#include "Game.h"
#include "Renderer.h"
#include "Texture.h"
#include "VertexArray.h"

MeshComponent::MeshComponent(Actor* owner, bool isSkeletal)
	:Component(owner)
	,mMesh(nullptr)
	,mTextureIndex(0)
	,mVisible(true)
	,mIsSkeletal(isSkeletal)
{
	mOwner->GetGame()->GetRenderer()->AddMeshComp(this);
}

MeshComponent::~MeshComponent()
{
	mOwner->GetGame()->GetRenderer()->RemoveMeshComp(this);
}

void MeshComponent::Draw(Shader* shader)
{
	if (mMesh)
	{
		// Set the world transform
		shader->SetMatrixUniform("uWorldTransform", 
			mOwner->GetWorldTransform());
		// Set specular power
		shader->SetFloatUniform("uSpecPower", mMesh->GetSpecPower());
		
		mMesh->ActivateTextures(shader);

		// Set the mesh's vertex array as active
		VertexArray* va = mMesh->GetVertexArray();
		if (va == nullptr)
		{
			int x = 1;
		}
		va->SetActive();
		// Draw
		if (!usesLighting_) //WSB 2019-3-29:  says "Light is bright; no directionality"
			//used by sky box
		{
			shader->SetVectorUniform("uAmbientLight", Vector3(1.0f, 1.0f, 1.0f));
			shader->SetVectorUniform("uDirLight.mDiffuseColor", Vector3::Zero);
			shader->SetVectorUniform("uDirLight.mSpecColor", Vector3::Zero);
		}
		glDrawElements(GL_TRIANGLES, va->GetNumIndices(), GL_UNSIGNED_INT, nullptr);

		//2023-03-16 WSB It's good practice to set bindings back to defaults when done
		glBindVertexArray(0);
		glActiveTexture(GL_TEXTURE0);
	}
}
