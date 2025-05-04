// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include <unordered_map>
#include <string>
#include <vector>
#include "Math.h"
#include "SoundEvent.h"
#include <SDL/SDL_types.h>
#include "SkyBox.h" //Carsen Mendoza
#include "CameraActor.h" //Carsen Mendoza
#include "CarCamera.h"
#include "KaboomEffect.h" //Ben watson
#include <cstdlib>  // For rand()
#include <ctime>    // For time()
#include <vector>
#include <iostream>//Caden
#include <cstdlib>//Caden
#include <ctime>//Caden
#include "FlatRock.h" //Carsen Mendoza

class Game
{
public:
	Game();
	bool Initialize();
	void RunLoop();
	void Shutdown();

	void AddActor(class Actor* actor);
	void RemoveActor(class Actor* actor);

	class Renderer* GetRenderer() { return mRenderer; }
	class AudioSystem* GetAudioSystem() { return mAudioSystem; }
	class PhysWorld* GetPhysWorld() { return mPhysWorld; }
	class HUD* GetHUD() { return mHUD; }
	
	// Manage UI stack
	const std::vector<class UIScreen*>& GetUIStack() { return mUIStack; }
	void PushUI(class UIScreen* screen);
	
	Uint32 mTicksCount;

	int getRandom() {//Caden

		return _random;//Caden
	}
	void setRandom() {//Caden
		srand(time(0));//Caden
		_random = rand() % 25;//Caden
	}//Caden
	enum GameState
	{
		EGameplay,
		EPaused,
		EGameOver, //Anand
		EQuit
	};
	
	GameState GetState() const { return mGameState; }
	void SetState(GameState state) { mGameState = state; }
	
	class Font* GetFont(const std::string& fileName);

	void LoadText(const std::string& fileName);
	const std::string& GetText(const std::string& key);

	class GPSkeleton* GetSkeleton(const std::string& fileName);

	class GPAnimation* GetAnimation(const std::string& fileName);
	// Game-specific
	void AddPlane(class PlaneActor* plane);
	void RemovePlane(class PlaneActor* plane);

	void AddFloor(class FloorActor* plane); //CARSEN MENDOZA
	void RemoveFloor(class FloorActor* plane); //CARSEN MENDOZA
	//void ChangeCamera(int mode);
	//CarActor* GetPlayerCar() { return mCarActor; } //ANAND
	std::vector<class PlaneActor*>& GetPlanes() { return mPlanes; }

	//I'm going to use these for scanning all objects that have a hitBox to do collisions
	//and damage.
	void addCPU(class CPUActor* cpu) { mCpuActors.push_back(cpu); } //Carsen Mendoza
	void removeCPU(class CPUActor* cpu);
	std::vector<class CPUActor*> GetCPUS() { return mCpuActors; } //Carsen Mendoza

	//void addCarBox(class BoxComponent* box) { CarBoxes.push_back(box); } //we'll never want to remove
																			//a box from the world boxes.
	//std::vector<class BoxComponent*> GetCarBoxes() { return CarBoxes; } //access function for worldBoxes
	void addRock(class Rock* rock) { Rocks.push_back(rock); }
	std::vector<class Rock*> GetRocks() { return Rocks; }

	bool IsPositionValid(const Vector2& position, const std::vector<Rock*> rocks, float minDistance); //Carsen
	float GetDistance(const Vector2& a, const Vector2& b); // Carsen

	class CarActor* GetPlayerCar() const { return mCarActor; } // ANAND-OCHIR AMARTUVSHIN
	int cntCPU() { return mCpuActors.size(); }  //Anand
	void removeCar(CarActor* car);  //Anand

private:
	void ProcessInput();
	void HandleKeyPress(int key);
	void UpdateGame();
	void GenerateOutput();
	void LoadData();
	void UnloadData();
	class CarActor* mCarActor;
	class CPUActor* cpu1;

	// All the actors in the game
	std::vector<class Actor*> mActors;
	std::vector<class UIScreen*> mUIStack;
	// Map for fonts
	std::unordered_map<std::string, class Font*> mFonts;
	// Map of loaded skeletons
	std::unordered_map<std::string, class GPSkeleton*> mSkeletons;
	// Map of loaded animations
	std::unordered_map<std::string, class Animation*> mAnims;

	// Map for text localization
	std::unordered_map<std::string, std::string> mText;
	// Any pending actors
	std::vector<class Actor*> mPendingActors;

	class Renderer* mRenderer;
	class AudioSystem* mAudioSystem;
	class PhysWorld* mPhysWorld;
	class HUD* mHUD;
	
	GameState mGameState;
	// Track if we're updating actors right now
	bool mUpdatingActors;

	// Game-specific code
	std::vector<class PlaneActor*> mPlanes;
	std::vector<class FloorActor*> mFloors;
	//need a vector for CPUActors
	std::vector<class CPUActor*> mCpuActors;
	//need a vector for the hitboxes of objects (not traffic cone)
	std::vector<class BoxComponent*> CarBoxes;
	std::vector<class Rock*> Rocks;

	class SpriteComponent* mCrosshair;
	SoundEvent mMusicEvent;

	//For random car sounds
	std::vector<std::string> startSounds;
	std::vector<std::string> disclaimerSounds;

	Uint32 mStartSoundTimer;
	bool mStartSoundPlayed;
	Uint32 mDisclaimerTimer;

	// Skybox pointer
	class SkyBox* mySkyBox;
	class CameraActor* mCameraActor;

	Actor* NewSphere = new Actor(this);
	Actor* NewSphere2 = new Actor(this);
	int _random;

	//Mya
	std::vector<std::string> mCPUNamePool;
	void LoadCPUNames();
};
