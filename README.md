# Modest Emulator

A desktop Game Boy emulator developed in C++.

![icon.png](resources/icon.png)

* [Who is this for?](#who-is-this-for)
* [Features](#features)
* [Technical Details](#technical-details)
* [Debugging](#debugging)
* [Test Results](#test-results)
* [Dependencies](#dependencies)
* [Building](#building)
* [License](#license)
* [Screenshots](#screenshots)


## Who is this for?

This emulator has a very minimalistic GUI so it is very easy to use it simple gaming. It remembers your games, and stored your progress.

However, it can also be used for developing either your own Game Boy emulator or your own games since it supports various debugging options listed in the section below.
 You can access all debugging features through **Debug** tab at the top of the main window.

## Features
* Play Game Boy games
* Game library - specify a folder that this emulator will scan for ROMs
* Save states - uses BESS save format with `.sna` extension to save emulation states so you continue playing from the exact place you stopped. Since it uses popular BESS format some other emulators should be compatible with the same state files.
* Game saves - games saves are what the actual game decided to save, and they have their own file format `.sav`
* Most popular MBCs are implemented - MBC1, MBC2, MBC3+RTC, MBC5 are implemented and functioning, maximizing the number of games you can possibly play.
* Convenient GUI 

## Technical details

This emulator implements:
* A fully functioning SM83 CPU with M-Cycle accuracy. Meaning the system can be updated multiple times during an instruction execution.
* PPU with accurate enough scanline rendering.
* APU with all four channels
* Several MBC chips (1,2,3,5)
* BESS saving states

Things that are **not** implemented:
* Game Boy Color support
* T-Cycle accurate CPU
* Several more MBC chips

## Debugging

There are several debugging features present in the GUI application.
All of the features are listed here.
* VRAM Viewer - allows you to view the contents of the VRAM data. Like tiles and
tilemaps.
* Memory Layout - displays the contents of all 64 KiB of emulator's memory.
* System Info - shows a list of all registers from all Game Boy modules and more.
* Control Menu - step through any number of CPU cycles or frames when paused.
* Sound - allows you to disable certain audio channels.
* Logging - conveniently view emulation logs.

Most of these features use functionality that is already in the emulator's core. So GUI application is mostly responsible for getting that data and displaying it with imgui.

## Test Results
To be filled...

## Dependencies
The emulator core doesn't have any dependencies on any libraries.

However, GUI application uses several libraries for rendering graphics to the screen and
for handling input.
All of them are shipped with the emulator so you don't have to install them yourself.

* glad
* glfw
* imgui (and several extensions)
* miniaudio
* stb_image
* iconfontcppheaders (font for UI)

*Note: these libraries are added as git submodules so to ensure that they all are updated and loaded run this command after cloning this repo.*

`git submodule update --init --recursive`

## Building

There are three main targets that you can build. They are called:
* ThaxCore
* ThaxGUI
* ThaxTests

You can then build this emulator by using these simple cmake commands:
```
cmake -S . -B build

cmake --build build 
       *OR*
cmake --build build --target {name of the target from above}
```

## License
This project is distribute under **MIT License**.

You can see find it here [LICENSE](https://github.com/StanislavDidus/Project-Thax/blob/main/LICENSE)

## Screenshots
![screenshot1.png](resources/screenshot1.png)
![screenshot2.png](resources/screenshot2.png)
![screenshot3.png](resources/screenshot3.png)
![screenshot4.png](resources/screenshot4.png)
