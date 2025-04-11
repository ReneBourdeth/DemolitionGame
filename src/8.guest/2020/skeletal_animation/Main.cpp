// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "Game.h"
#include <iostream>//Caden
#include <cstdlib>//Caden
#include <ctime>//Caden
int main(int argc, char** argv)
{
	Game game;
	bool success = game.Initialize();
	srand(time(0));//Caden
	if (success)
	{
		srand(time(0));//Caden
		game.RunLoop();
	}
	game.Shutdown();
	return 0;
}
