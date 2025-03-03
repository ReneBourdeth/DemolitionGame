// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include <string>

class Texture
{
public:
	Texture();
	~Texture();
	
	bool Load(const std::string& fileName);
	void Unload();
	void CreateFromSurface(struct SDL_Surface* surface);
	
	void SetActive();
	
	int GetWidth() const { return mWidth; }
	int GetHeight() const { return mHeight; }
	const std::string& GetTextureName() const { return mTextureName; } //2023-03-16 WSB see below
	const std::string& GetTextureType() const { return mTextureType; } //2023-03-16 WSB see below
private:
	unsigned int mTextureID;
	int mWidth;
	int mHeight;
	std::string mTextureType;   //2023-03-16 WSB: I am putting this in here because
	                            // Assimp likes to load this information.
	                            // Maybe we can take it out later if there's no need
	std::string mTextureName;   //Ditto
};
