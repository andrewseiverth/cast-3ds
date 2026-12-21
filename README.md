# Cast (3DS Port)

Cast was originally created as [my final project](https://github.com/andrewseiverth/FEH-SDP) for first year engineering class. After finishing the project I thought that it would be a cool idea to try porting the game to a real gaming console, so I chose my homebrewed 2DS.

![Main Menu on a 2DS](docs/images/MainMenu2DS.jpeg)

## Features

### Currently Implemented Features

- Main Menu
- Movement
- Graphics
- Sound/Music
- Randomized Fishing
- Fish Caught Display

### Still to be Ported

- Bait Shop
- Fish Log
- Statistics
- Save File

### Pontential Additional Features for Future Updates

- Fish Facts
- Advanced Fishing Mechanics
- Character Customization
- Aquarium
- Expanded Map

![Gameplay Screenshot](docs/images/Gameplay.png)

## Installation

The .3dsx file can be obtained from the [releases page](https://github.com/andrewseiverth/cast-3ds/releases/). Place the .3dsx file in 3ds folder on the SD card. Game can be launched from the Homebrew Launcher. A .cia file may come with a later release.

[Homebrewed](https://3ds.hacks.guide) 3DS (Old, New, or 2DS) required.

**More Information**: [https://wiki.hacks.guide/wiki/3DS:Installing_software](https://wiki.hacks.guide/wiki/3DS:Installing_software)

### Tested Platforms & Known Issues

- Tested on 2DS
- Tested on Azahar Emulator on macOS 27
  - Sound not working
  - Game closes immediately upon relaunching after quitting
    - **Solution:** Quit and reopen Azahar before relaunching the game

## Compiling

1. Install the [devKit from devKitPro](https://devkitpro.org/wiki/Getting_Started) for your platform. If you have issues with the documentation just ask AI.
2. Clone the repo. `git clone https://github.com/andrewseiverth/cast-3ds`
3. Build with Makefile
   - Unix (macOS/Linux): `make`
   - Windows: `mingw32-make`

## Credits

### Menu Buttons

- Generated with retrodiffusion.ai
- Aseprite

### Menu Background

- magnific.com

### Main Game Parallax Background

- Generated with retrodiffusion.ai
- Aseprite
  
### Fish

- Generated with Gemini
- Aseprite
  
### Fisherman, hook, boat

- CraftPix.net
- Aseprite
  
### Sounds/Music

- epedemicsound.com

The original code for this game was created by Andrew Seiverth and Preston Duncan. The game was ported to 3DS by Andrew Seiverth. AI was used as a collaborator for parts of the porting process.
