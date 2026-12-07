AINCRAD - FLOATING FRONTIER (C++ PROTOTYPE)
===========================================

This is a native C++ remake of the browser prototype's Floor 01 exploration demo.
It uses raylib for drawing and keyboard input.

FEATURES
--------
- Floating island meadow, distant tower, clouds and a moving airship
- Player movement with WASD or arrow keys
- Wayfarer NPC interaction
- Three collectible memory shards
- Sky Gate that activates after all three shards are collected
- Quest counter and dialogue messages

CONTROLS
--------
WASD or Arrow Keys : Move
E or Enter         : Interact with the Wayfarer / Sky Gate
Enter or click     : Start the game
Esc                : Quit

BUILD REQUIREMENTS
------------------
- A C++17 compiler
- CMake 3.16 or newer
- raylib 4.0 or newer

BUILD (CMake)
-------------
From this folder, run:

  cmake -S . -B build
  cmake --build build --config Release

Then run the executable:

  Windows: build\Release\aincrad.exe  (or build\aincrad.exe, depending on generator)
  Linux:   ./build/aincrad
  macOS:   ./build/aincrad

Install raylib first if CMake reports that it cannot find the package.
Official raylib site: https://www.raylib.com/

NOTE
----
This is a small single-player exploration prototype, not a full MMORPG.
The names and setting are used here as a fan-style prototype concept; no original
commercial game assets are included. All scenery is drawn from basic shapes.
