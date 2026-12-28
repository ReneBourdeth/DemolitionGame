# Demolition Derby

A 3D demolition derby game written in C++ with OpenGL and SDL2. Drive around the arena, ram the CPU cars and be the last one running.

![Start menu](docs/menu.png)

| Night | Day |
|---|---|
| ![Night race with CPU cars](docs/gameplay-night.jpg) | ![Day race](docs/gameplay-day.jpg) |

## Tech

- C++, Visual Studio 2022 (toolset v143, Win32)
- OpenGL, GLEW, SOIL
- SDL2, SDL2_image, SDL2_mixer, SDL2_ttf
- FMOD Studio (audio)
- Assimp (3D model loading)
- RapidJSON

## Controls

| Key | Action |
|---|---|
| W / S | Accelerate / reverse |
| A / D | Steer |
| Left Shift + W | Boost |
| R | Rewind |
| Space | Horn |
| Esc | Pause |

## Build and run (Windows)

1. Install Visual Studio 2022 with the C++ desktop workload.
2. Install the FMOD Studio API for Windows in its default folder, `C:\Program Files (x86)\FMOD SoundSystem\`. The project was built with version 1.9.21 and links against its `lowlevel` and `studio` libraries.
3. Put an `External` folder **next to** this repository's folder, with `Assimp`, `GLEW`, `SDL`, `SOIL` and `rapidjson` inside. All except Assimp come with the [Game Programming in C++ code](https://github.com/gameprogcpp/code).
4. Open `360RacingGame.sln`, let NuGet restore the packages, and build `Debug | Win32`.
5. Run it from Visual Studio, so that the game finds the `Assets` and `Shaders` folders.

## Team

Carsen Mendoza, Rene Bourdeth, Mya Carey, Caden Honea, Anand-Ochir Amartuvshin, Sameen Rahman, Justin Peeler, Carson Smith

## My contribution (Rene Bourdeth)

- Built and updated the FMOD sound banks used by the game.
- Connected sounds to gameplay: engine start, acceleration, drifting, horn, crashes, boost, rewind, explosions and the crowd.
- Added random voice lines for the race start, the disclaimer and explosions.
- Updated one of the track models.
- Worked with Anand-Ochir Amartuvshin on the first version of the car movement.

## Credits

- Based on the code from *Game Programming in C++* by Sanjay Madhav (BSD 3-Clause, Copyright (c) 2017). See [LICENSE-GameProgrammingInCpp.txt](LICENSE-GameProgrammingInCpp.txt).
- The repository includes a compiled copy of [Assimp](https://github.com/assimp/assimp). See [LICENSE-Assimp.txt](LICENSE-Assimp.txt).
- "Racing Car" by Willy Decarpentrie, CC Attribution, from Sketchfab.
- Explosion effect shared by Ben Watson.
- Voice lines by Caden Honea.
- Sound effects from [Pixabay](https://pixabay.com/sound-effects/).
- Font: Silkscreen by Jason Kottke, under the SIL Open Font License 1.1.
- Traffic cone models by "Andrija" and road pieces from a "Stylized Racing Pack".
- We are still confirming the source of some models, including the monster truck, barriers, rocks, tree and terrain. If one of them is yours, please open an issue and we will credit or remove it.

Large files and unused models were removed from the Git history, so older commits may not run.
