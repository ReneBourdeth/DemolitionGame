// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "VertexArray.h"
#include <GL/glew.h>
#include "AssimpVertex.h" //needed so we can get the size of a AssimpVertex

VertexArray::VertexArray(const void* verts, unsigned int numVerts, 
	Layout layout,
	const unsigned int* indices, unsigned int numIndices)
	:mNumVerts(numVerts)
	, mNumIndices(numIndices)
{
	// Create vertex array
	glGenVertexArrays(1, &mVertexArray);
	glBindVertexArray(mVertexArray);

	unsigned int vertexSize = sizeof(AssimpVertex);

	// Create vertex buffer
	glGenBuffers(1, &mVertexBuffer);
	glBindBuffer(GL_ARRAY_BUFFER, mVertexBuffer);
	glBufferData(GL_ARRAY_BUFFER, numVerts * vertexSize, verts, GL_STATIC_DRAW);

	// Create index buffer
	glGenBuffers(1, &mIndexBuffer);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mIndexBuffer);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, numIndices * sizeof(unsigned int), indices, GL_STATIC_DRAW);

	// Specify the vertex attributes
	// 
	 
	int nextAttribute = 0; //Which attribute will we set next? Do them in order.
	                       //It's position, normal, texture for PosNormText, but
						   // position, normal, boneIDs, bone weights, texture otherwise.
						   // 
		// Position is 3 floats
	glEnableVertexAttribArray(nextAttribute);
	glVertexAttribPointer(nextAttribute++, 3, GL_FLOAT, GL_FALSE, vertexSize, 0);
		// Normal is 3 floats
	glEnableVertexAttribArray(nextAttribute);
	glVertexAttribPointer(nextAttribute++, 3, GL_FLOAT, GL_FALSE, vertexSize,
		(void*)offsetof(AssimpVertex, n1));

	if (layout == PosNormSkinTex)
	{
		// Skinning indices (keep as ints)
		glEnableVertexAttribArray(nextAttribute);
		glVertexAttribIPointer(nextAttribute++, 4, GL_UNSIGNED_BYTE, vertexSize,
			(void*)offsetof(AssimpVertex, m_BoneIDs));
		// Skinning weights (convert to floats)
		glEnableVertexAttribArray(nextAttribute);
		glVertexAttribPointer(nextAttribute++, 4, GL_UNSIGNED_BYTE, GL_TRUE, vertexSize,
			(void*)offsetof(AssimpVertex, m_Weights));
	}

	// Texture coordinates is 2 floats
	glEnableVertexAttribArray(nextAttribute);
	glVertexAttribPointer(nextAttribute++, 2, GL_FLOAT, GL_FALSE, vertexSize,
		(void*)offsetof(AssimpVertex, t1));

	glBindVertexArray(0); //This line " break[s] the existing vertex array object binding"
	// (https://registry.khronos.org/OpenGL-Refpages/gl4/html/glBindVertexArray.xhtml)
}

VertexArray::~VertexArray()
{
	glDeleteBuffers(1, &mVertexBuffer);
	glDeleteBuffers(1, &mIndexBuffer);
	glDeleteVertexArrays(1, &mVertexArray);
}

void VertexArray::SetActive()
{
	glBindVertexArray(mVertexArray);
}
