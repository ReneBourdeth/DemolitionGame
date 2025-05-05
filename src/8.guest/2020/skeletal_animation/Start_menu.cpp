//Implemented by Anand & Justin
#include "Start_menu.h"
#include "Game.h"
#include <SDL/SDL.h>

Start_menu::Start_menu(Game* game)
    : UIScreen(game)
{
    mGame->SetState(Game::EMenu);

    SetRelativeMouseMode(false);

    mBackground = new Texture();
    mBackground->Load("Assets/StartBackground.png"); //Carsen -- wanted a background for the start menu
    SetTitle("Welcome to Demolition Derby", Vector3(1, 1, 1), 48);
    

    AddButton("Start", [this]() {
        SetRelativeMouseMode(true);
        mGame->SetState(Game::EGameplay);
        this->Close();
     });

    AddButton("Quit", [this]() {
        mGame->SetState(Game::EQuit);
        this->Close();
     });
}

Start_menu::~Start_menu()
{
    SetRelativeMouseMode(true);
}
