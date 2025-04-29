// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

//edited by Greg Kopack, Will Briggs, John Akpinar to add loading 3d models

#include "Game.h"
#include <algorithm>
#include "Renderer.h"
#include "AudioSystem.h"
#include "PhysWorld.h"
#include "Actor.h"
#include "UIScreen.h"
#include "HUD.h"
#include "MeshComponent.h"
#include "PlaneActor.h"
#include "FloorActor.h" //Carsen Mendoza
#include "BallActor.h"
#include "PauseMenu.h"
#include <SDL/SDL.h>
#include <SDL/SDL_ttf.h>
#include "Font.h"
#include <fstream>
#include <sstream>
#include <rapidjson/document.h>
#include "GPSkeleton.h"
#include "GPAnimation.h"
#include "AssimpActor.h"
#include "Texture.h" //2023-03-16 WSB
#include <assimp/scene.h>//2023-03-16 WSB
#include "AssimpAnimation.h" //WSB try taking this out once debugging's done
#include "WorldActor.h" //Carsen & Caden & Carson
#include "TrackActor.h" //Carsen & Caden
#include "Barrarerer.h" //Caden
#include "Traficcone.h"
#include "WorldActor.h"
#include "CarActor.h"
#include "CPUActor.h" //Anand
#include <iostream>//Caden
#include <cstdlib>//Caden
#include <ctime>//Caden
#include "TrackActorSQUARE.h"//caden
#include "TrackActorU.h"//caden
#include "Grandstand.h"//caden
#include "TrackActorY.h"//cADEN
#include "RockTrack1A.h"//caden
#include "RockTrack1B.h"//caden
#include "RockTrack2A.h"//caden
#include "RockTrack2B.h"//caden
#include "RockTrack3A.h"//caden
#include "RockTrack3B.h"//caden
#include "RockTrack4A.h"//caden
#include "RockTrack4B.h"//caden
#include "RockTrack5A.h"//caden
#include "RockTrack5B.h"//caden
#include "TrackActor8.h"//cADEN
Game::Game()
	:mRenderer(nullptr)
	, mAudioSystem(nullptr)
	, mPhysWorld(nullptr)
	, mGameState(EGameplay)
	, mUpdatingActors(false)
{
	srand(static_cast<unsigned int>(time(nullptr)));
}

bool Game::Initialize()
{
	if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0)
	{
		SDL_Log("Unable to initialize SDL: %s", SDL_GetError());
		return false;
	}

	// Create the renderer
	mRenderer = new Renderer(this);
	if (!mRenderer->Initialize(1024.0f, 768.0f))
	{
		SDL_Log("Failed to initialize renderer");
		delete mRenderer;
		mRenderer = nullptr;
		return false;
	}

	// Create the audio system
	mAudioSystem = new AudioSystem(this);
	if (!mAudioSystem->Initialize())
	{
		SDL_Log("Failed to initialize audio system");
		mAudioSystem->Shutdown();
		delete mAudioSystem;
		mAudioSystem = nullptr;
		return false;
	}

	// Create the physics world
	mPhysWorld = new PhysWorld(this);

	// Initialize SDL_ttf
	if (TTF_Init() != 0)
	{
		SDL_Log("Failed to initialize SDL_ttf");
		return false;
	}

	LoadData();

	mTicksCount = SDL_GetTicks();

	return true;
}

void Game::RunLoop()
{
	srand(time(0));//Caden
	setRandom();//Caden
	while (mGameState != EQuit)
	{
		ProcessInput();
		srand(time(0));//Caden

		UpdateGame();
		GenerateOutput();
	}
}

void Game::AddPlane(PlaneActor* plane)
{
	mPlanes.emplace_back(plane);
}

void Game::RemovePlane(PlaneActor* plane)
{
	auto iter = std::find(mPlanes.begin(), mPlanes.end(), plane);
	mPlanes.erase(iter);
}

void Game::AddFloor(FloorActor* plane)
{
	mFloors.emplace_back(plane);
}

void Game::RemoveFloor(FloorActor* plane)
{
	auto iter = std::find(mFloors.begin(), mFloors.end(), plane);
	mFloors.erase(iter);
}

void Game::removeCPU(CPUActor* cpu)
{
	auto iter = std::find(mCpuActors.begin(), mCpuActors.end(), cpu);
	mCpuActors.erase(iter);
}

void Game::ProcessInput()
{
	SDL_Event event;
	while (SDL_PollEvent(&event))
	{
		switch (event.type)
		{
		case SDL_QUIT:
			mGameState = EQuit;
			break;
			// This fires when a key's initially pressed
		case SDL_KEYDOWN:
			if (!event.key.repeat)
			{
				if (mGameState == EGameplay)
				{
					HandleKeyPress(event.key.keysym.sym);
				}
				else if (!mUIStack.empty())
				{
					mUIStack.back()->
						HandleKeyPress(event.key.keysym.sym);
				}
			}
			break;
		case SDL_MOUSEBUTTONDOWN:
			if (mGameState == EGameplay)
			{
				HandleKeyPress(event.button.button);
			}
			else if (!mUIStack.empty())
			{
				mUIStack.back()->
					HandleKeyPress(event.button.button);
			}
			break;
		default:
			break;
		}
	}

	const Uint8* state = SDL_GetKeyboardState(NULL);
	if (mGameState == EGameplay)
	{
		for (auto actor : mActors)
		{
			if (actor->GetState() == Actor::EActive)
			{
				actor->ProcessInput(state);
			}
		}
	}
	else if (!mUIStack.empty())
	{
		mUIStack.back()->ProcessInput(state);
	}
}

void Game::HandleKeyPress(int key)
{
	switch (key)
	{
	case SDLK_ESCAPE:
		// Create pause menu
		new PauseMenu(this);
		break;
	case '-':
	{
		// Reduce master volume
		float volume = mAudioSystem->GetBusVolume("bus:/");
		volume = Math::Max(0.0f, volume - 0.1f);
		mAudioSystem->SetBusVolume("bus:/", volume);
		break;
	}
	case '=':
	{
		// Increase master volume
		float volume = mAudioSystem->GetBusVolume("bus:/");
		volume = Math::Min(1.0f, volume + 0.1f);
		mAudioSystem->SetBusVolume("bus:/", volume);
		break;
	}
	case '1':
	{
		// Load English text
		LoadText("Assets/English.gptext");
		break;
	}
	case '2':
	{
		// Load Russian text
		LoadText("Assets/Russian.gptext");
		break;
	}
	case SDL_BUTTON_LEFT:
	{
		break;
	}
	default:
		break;
	}
}

void Game::UpdateGame()
{
	// Compute delta time
	// Wait until 16ms has elapsed since last frame
	while (!SDL_TICKS_PASSED(SDL_GetTicks(), mTicksCount + 16))
		;

	float deltaTime = (SDL_GetTicks() - mTicksCount) / 1000.0f;
	if (deltaTime > 0.05f)
	{
		deltaTime = 0.05f;
	}
	mTicksCount = SDL_GetTicks();

	if (mGameState == EGameplay)
	{
		// Update all actors
		mUpdatingActors = true;

		// Update all actors
		mUpdatingActors = true;
		// match Skybox's position to the camera's
		mySkyBox->SetPosition(mCarActor->GetPosition());

		for (auto actor : mActors)
		{
			actor->Update(deltaTime);
		}
		mUpdatingActors = false;

		// Move any pending actors to mActors
		for (auto pending : mPendingActors)
		{
			pending->ComputeWorldTransform();
			mActors.emplace_back(pending);
		}
		mPendingActors.clear();

		// Add any dead actors to a temp vector
		std::vector<Actor*> deadActors;
		for (auto actor : mActors)
		{
			if (actor->GetState() == Actor::EDead)
			{
				deadActors.emplace_back(actor);
			}
		}

		// Delete dead actors (which removes them from mActors)
		for (auto actor : deadActors)
		{
			delete actor;
		}
	}

	// Update audio system
	mAudioSystem->Update(deltaTime);

	// Update UI screens
	for (auto ui : mUIStack)
	{
		if (ui->GetState() == UIScreen::EActive)
		{
			ui->Update(deltaTime);
		}
	}
	// Delete any UIScreens that are closed
	auto iter = mUIStack.begin();
	while (iter != mUIStack.end())
	{
		if ((*iter)->GetState() == UIScreen::EClosing)
		{
			delete* iter;
			iter = mUIStack.erase(iter);
		}
		else
		{
			++iter;
		}
	}
	
	if (getRandom() == 1) {
		DirectionalLight& dir = mRenderer->GetDirectionalLight();//caden
		//make and changes the lighting color and direction and brightness through time
		float time = SDL_GetTicks() * 0.001;//caden
		dir.mDirection = Vector3(cosf(time), tanf(time), tanf(time));//caden
		dir.mDiffuseColor = Vector3(cosf(time), tanf(time), tanf(time));//caden
		dir.mSpecColor = Vector3(cosf(time), tanf(time), tanf(time));//caden
	}
	if (getRandom() == 2) {
		DirectionalLight& dir = mRenderer->GetDirectionalLight();//caden
		//make and changes the lighting color and direction and brightness through time
		float time = SDL_GetTicks() * 0.001;//caden
		dir.mDirection = Vector3(tanf(time), tanf(time), tanf(time));//caden
		dir.mDiffuseColor = Vector3(tanf(time), tanf(time), tanf(time));//caden
		dir.mSpecColor = Vector3(tanf(time), tanf(time), tanf(time));//caden
	}
	if (getRandom() == 3) {
		DirectionalLight& dir = mRenderer->GetDirectionalLight();//caden
		//make and changes the lighting color and direction and brightness through time
		float time = SDL_GetTicks() * 0.001;//caden
		dir.mDirection = Vector3(sinf(time), cosf(time), tanf(time));//caden
		dir.mDiffuseColor = Vector3(sinf(time), cosf(time), tanf(time));//caden
		dir.mSpecColor = Vector3(sinf(time), cosf(time), tanf(time));//caden
	}
	//fix


	//for each (CPUActor* cpu in mCpuActors) //Carsen Mendoza 4/9/25 --- used to see box boundaries.
	//{
	//	NewSphere->SetPosition(cpu->getHitBox()->GetObjectBox().mMin);
	//	NewSphere->SetScale(5.0f);
	//	MeshComponent* mc = new MeshComponent(NewSphere);
	//	mc->SetMesh(GetRenderer()->GetMesh("Assets/Sphere.gpmesh"));

	//	NewSphere2->SetPosition(cpu->getHitBox()->GetObjectBox().mMax);
	//	NewSphere2->SetScale(5.0f);
	//	mc = new MeshComponent(NewSphere2);
	//	mc->SetMesh(GetRenderer()->GetMesh("Assets/Sphere.gpmesh"));
	//}

}

void Game::GenerateOutput()
{
	mRenderer->Draw();
}

void Game::LoadData()
{
	// Load English text
	LoadText("Assets/English.gptext");

	// Create actors
	Actor* a = nullptr;
	Quaternion q;

	//a = new FloorActor(this);
	//a->SetPosition(Vector3(-25000, -25000, -5000)); //quick test push push push

	a = new WorldActor(this); //Caden & Carsen & Carson
	a->SetPosition(Vector3(100000.0f, 90000.0f, -300));
	//a = new WorldActor(this); //Caden & Carsen & Carson
	//a->SetPosition(Vector3(85000.0f, 85000.0f, -300));

	//leaving a comment to push a merge to main. -- Carsen Mendoza
	srand(time(0));//Caden
	int map = rand() % 32;//Caden
	
	if (true) {
		a = new TrackActor(this); //Caden
		a->SetPosition(Vector3(0, -5500, -400));//Caden
		a = new Traficcone(this); //Caden
		a->SetPosition(Vector3(0, -5500, -300));
		//if (rand() % 1 == 1) {
		//	a = new RockTrack1A(this); //Caden
		//	a->SetPosition(Vector3(0, -5500, -500));
		//}
		//else{
		//	a = new RockTrack1B(this); //Caden
		//	a->SetPosition(Vector3(0, -5500, -500));
		//}
		
		a = new RockTrack1A(this);
		a->SetPosition(Vector3(-1500, -5500, -500));

		// 
		//a = new Grandstand(this); //Caden
		//a->SetPosition(Vector3(0, -5500, -300));//Caden
	}
	//if (10 < map && map <= 20) {
	//	a = new TrackActorSQUARE(this); //Caden
	//	a->SetPosition(Vector3(0, -5500, -400));//Caden
	//	a = new Traficcone(this); //Caden
	//	a->SetPosition(Vector3(0, -5500, -300)); //Caden
	//	if (rand() % 1 == 1) {
	//		a = new RockTrack2A(this); //Caden
	//		a->SetPosition(Vector3(0, -5500, -500));
	//	}
	//	else {
	//		a = new RockTrack2B(this); //Caden
	//		a->SetPosition(Vector3(0, -5500, -500));
	//	}
	//	//a = new Grandstand(this); //Caden
	//	//a->SetPosition(Vector3(0, -5500, -300));//Caden
	//}
	//if (20 < map && map <= 30) {
	//	a = new TrackActorU(this); //Caden
	//	a->SetPosition(Vector3(0, -5500, -400));//Caden
	//	a = new Traficcone(this); //Caden
	//	a->SetPosition(Vector3(4000, -5500, -300)); //Caden
	//	a = new Traficcone(this); //Caden
	//	a->SetPosition(Vector3(-11000, -20000, -300)); //Caden
	//	a = new Traficcone(this); //Caden
	//	a->SetPosition(Vector3(-11000, 8000, -300)); //Caden
	//	if (rand() % 1 == 1) {
	//		a = new RockTrack3A(this); //Caden
	//		a->SetPosition(Vector3(0, -5500, -500));
	//	}
	//	else {
	//		a = new RockTrack3B(this); //Caden
	//		a->SetPosition(Vector3(0, -5500, -500));
	//	}
	//	//a = new Grandstand(this); //Caden
	//	//a->SetPosition(Vector3(0, -5500, -300));//Caden
	//}
	//if (map > 31) {
	//	a = new TrackActorY(this); //Caden
	//	a->SetPosition(Vector3(0, -5500, -400));//Caden
	//	a = new Traficcone(this); //Caden
	//	a->SetPosition(Vector3(0, -5500, -300)); //Caden
	//	if (rand() % 1 == 1) {
	//		a = new RockTrack4A(this); //Caden
	//		a->SetPosition(Vector3(0, -5500, -500));
	//	}
	//	else {
	//		a = new RockTrack4B(this); //Caden
	//		a->SetPosition(Vector3(0, -5500, -500));
	//	}
	//	//a = new Grandstand(this); //Caden
	//	//a->SetPosition(Vector3(0, -5500, -300));//Caden
	//}

	//if (30 < map && map <= 40) {
	//	a = new TrackActor8(this); //Caden
	//	a->SetPosition(Vector3(0, -5500, -400));//Caden
	//	a = new Traficcone(this); //Caden
	//	a->SetPosition(Vector3(0, -5500, -300)); //Caden
	//	if (rand() % 1 == 1) {
	//		a = new RockTrack5A(this); //Caden
	//		a->SetPosition(Vector3(0, -5500, -400));
	//	}
	//	else {
	//		a = new RockTrack5B(this); //Caden
	//		a->SetPosition(Vector3(0, -5500, -400));
	//	}
	//	//a = new Grandstand(this); //Caden
	//	//a->SetPosition(Vector3(0, -5500, -300));//Caden
	//}
	a = new Barrarerer(this); //Caden
	a->SetPosition(Vector3(0, -5000, -300)); //Caden

	

	//setup skybox
	mySkyBox = new SkyBox(this);

	// Camera actor
	mCameraActor = new CameraActor(this);
	mCarActor = new CarActor(this);

	/*a = new CPUActor(this);
	a->SetPosition(Vector3(14500.0f, -5500, 250));*/
	//24
	// Setup lights
	mRenderer->SetAmbientLight(Vector3(0.2f, 0.2f, 0.2f));
	DirectionalLight& dir = mRenderer->GetDirectionalLight();
	dir.mDirection = Vector3(0.0f, -0.707f, -0.707f);
	dir.mDiffuseColor = Vector3(0.78f, 0.88f, 1.0f);
	dir.mSpecColor = Vector3(0.8f, 0.8f, 0.8f);

	// UI elements
	mHUD = new HUD(this); 
	mHUD->SetCar(mCarActor); //Mya

	// Start music -- Removed music for now because it's an ear-sore! -- Carsen Mendoza
	//mMusicEvent = mAudioSystem->PlayEvent("event:/Music");

	// Enable relative mouse mode for camera look
	SDL_SetRelativeMouseMode(SDL_TRUE);
	// Make an initial call to get relative to clear out
	SDL_GetRelativeMouseState(nullptr, nullptr);

	int numCPUs = 5 + rand() % 6; // Random number between 5 and 10 ! >:) -- Carsen Mendoza

	std::vector<CPUActor*> cpuActors;

	//for (int i = 0; i < numCPUs; ++i)
	//{
	//	CPUActor* cpu = new CPUActor(this);

	//	// Generate a random position in a specified range
	//	float x = -20000.0f + static_cast<float>(rand() % 45000); // Range: [-20000, 25000]
	//	float y = -20000.0f + static_cast<float>(rand() % 45000); // Range: [-20000, 25000]

	//	cpu->SetPosition(Vector3(x, y, 0.0f));
	//}

}

void Game::UnloadData()
{
	//2022-05-11 WSB I commented this out because it's crashing; I think this is coz
	// I have some actors now that are shared by Assimp demo. I hope when that's no longer
	// true the crash will go away and I can uncomment this
	
	// Delete actors
	// Because ~Actor calls RemoveActor, have to use a different style loop
	//while (!mActors.empty())
	//{
	//	delete mActors.back();
	//}

	// Clear the UI stack
	while (!mUIStack.empty())
	{
		delete mUIStack.back();
		mUIStack.pop_back();
	}

	if (mRenderer)
	{
		mRenderer->UnloadData();
	}

	// Unload fonts
	for (auto f : mFonts)
	{
		f.second->Unload();
		delete f.second;
	}

	// Unload skeletons
	for (auto s : mSkeletons)
	{
		delete s.second;
	}

	// Unload animations
	for (auto a : mAnims)
	{
		delete a.second;
	}
}

void Game::Shutdown()
{
	UnloadData();
	TTF_Quit();
	delete mPhysWorld;
	if (mRenderer)
	{
		mRenderer->Shutdown();
	}
	if (mAudioSystem)
	{
		mAudioSystem->Shutdown();
	}
	SDL_Quit();
}

void Game::AddActor(Actor* actor)
{
	// If we're updating actors, need to add to pending
	if (mUpdatingActors)
	{
		mPendingActors.emplace_back(actor);
	}
	else
	{
		mActors.emplace_back(actor);
	}
}

void Game::RemoveActor(Actor* actor)
{
	// Is it in pending actors?
	auto iter = std::find(mPendingActors.begin(), mPendingActors.end(), actor);
	if (iter != mPendingActors.end())
	{
		// Swap to end of vector and pop off (avoid erase copies)
		std::iter_swap(iter, mPendingActors.end() - 1);
		mPendingActors.pop_back();
	}

	// Is it in actors?
	iter = std::find(mActors.begin(), mActors.end(), actor);
	if (iter != mActors.end())
	{
		// Swap to end of vector and pop off (avoid erase copies)
		std::iter_swap(iter, mActors.end() - 1);
		mActors.pop_back();
	}
}

void Game::PushUI(UIScreen* screen)
{
	mUIStack.emplace_back(screen);
}

Font* Game::GetFont(const std::string& fileName)
{
	auto iter = mFonts.find(fileName);
	if (iter != mFonts.end())
	{
		return iter->second;
	}
	else
	{
		Font* font = new Font(this);
		if (font->Load(fileName))
		{
			mFonts.emplace(fileName, font);
		}
		else
		{
			font->Unload();
			delete font;
			font = nullptr;
		}
		return font;
	}
}


void Game::LoadText(const std::string& fileName)
{
	// Clear the existing map, if already loaded
	mText.clear();
	// Try to open the file
	std::ifstream file(fileName);
	if (!file.is_open())
	{
		SDL_Log("Text file %s not found", fileName.c_str());
		return;
	}
	// Read the entire file to a string stream
	std::stringstream fileStream;
	fileStream << file.rdbuf();
	std::string contents = fileStream.str();
	// Open this file in rapidJSON
	rapidjson::StringStream jsonStr(contents.c_str());
	rapidjson::Document doc;
	doc.ParseStream(jsonStr);
	if (!doc.IsObject())
	{
		SDL_Log("Text file %s is not valid JSON", fileName.c_str());
		return;
	}
	// Parse the text map
	const rapidjson::Value& actions = doc["TextMap"];
	for (rapidjson::Value::ConstMemberIterator itr = actions.MemberBegin();
		itr != actions.MemberEnd(); ++itr)
	{
		if (itr->name.IsString() && itr->value.IsString())
		{
			mText.emplace(itr->name.GetString(), 
				itr->value.GetString());
		}
	}
}

const std::string& Game::GetText(const std::string& key)
{
	static std::string errorMsg("**KEY NOT FOUND**");
	// Find this text in the map, if it exists
	auto iter = mText.find(key);
	if (iter != mText.end())
	{
		return iter->second;
	}
	else
	{
		return errorMsg;
	}
}

GPSkeleton* Game::GetSkeleton(const std::string& fileName)
{
	//WSB 2024-06-14 Note this will NOT work with Assimp.
	//Probably should put in a check that filename ends with ".gpskel"
	auto iter = mSkeletons.find(fileName);
	if (iter != mSkeletons.end())
	{
		return iter->second;
	}
	else
	{
		GPSkeleton* sk = new GPSkeleton();
		if (sk->Load(fileName))
		{
			mSkeletons.emplace(fileName, sk);
		}
		else
		{
			delete sk;
			sk = nullptr;
		}
		return sk;
	}
}

GPAnimation* Game::GetAnimation(const std::string& fileName)
{
	//WSB 2024-06-14 Note this will NOT work with Assimp.
	//Probably should put in a check that filename ends with ".gpanim"
	auto iter = mAnims.find(fileName);
	if (iter != mAnims.end())
	{
		return (GPAnimation*) iter->second;
	}
	else
	{
		GPAnimation* anim = new GPAnimation();
		if (anim->Load(fileName))
		{
			mAnims.emplace(fileName, anim);
		}
		else
		{
			delete anim;
			anim = nullptr;
		}
		return anim;
	}
}
