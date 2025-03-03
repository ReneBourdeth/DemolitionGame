// ----------------------------------------------------------------
// By Will Briggs 6-5-2024 to link Assimp library to...
// Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once

#include "Mesh.h"

//WSB moved from Mesh.cpp 2023-03-07 This has to be here so LoadAssimpMeshes can see and use it.
//I can't just make LoadAssimpMeshes a member of Mesh, as it loads *multiple* Meshes. I *could*
//put LoadAssimpMeshes in Mesh.cpp. But it makes sense to put this here I think.
#define MAX_BONE_INFLUENCE 4 //Maybe later AssimpVertex can hide in vertexArray.cpp, if it
#define MAX_WEIGHT 48 //Looks like in Madhav his max weight is 48.
//IDK if it should be bigger
//WSB 2024-06-12
struct AssimpVertex
{
    Vertex p1, p2, p3, n1, n2, n3;
    Vertex t1, t2;
    char m_BoneIDs[MAX_BONE_INFLUENCE];//bone indexes which will influence this vertex
    char m_Weights[MAX_BONE_INFLUENCE];//weights from each bone
};
