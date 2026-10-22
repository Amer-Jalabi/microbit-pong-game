# Micro:bit Pong Game

## Description
A simple two-player Pong game developed for the BBC Micro:bit using C++ with the CODAL runtime and ARM Assembly for collision detection and ball physics.

The Pong game implementation, including the main C++ and ARM Assembly code, was created by me. The game runs using the Micro:bit v2 API, CODAL runtime, build system, and supporting code provided in the `microbit-v2-samples-master` project. I did not create the Micro:bit API, CODAL runtime, build system, or the other supporting framework code.

The `microbit-v2-samples-master` project is included in this repository under the MIT License. Its original copyright and license information can be found in [`microbit-v2-samples-master/LICENSE`](microbit-v2-samples-master/LICENSE).

## Requirements
- BBC Micro:bit (v2 recommended)
- USB cable to connect the Micro:bit to your computer
- Python 3 installed
- The build tools and dependencies required by the included `microbit-v2-samples-master` project

## Installation

Clone the repository:

```bash
git clone https://github.com/Amer-Jalabi/microbit-pong-game.git
```

## Usage

Navigate to the Micro:bit samples project directory and build the project:

```bash
cd microbit-pong-game/microbit-v2-samples-master
python3 build.py
```

After building:
1. Locate the generated `.hex` file inside the `microbit-v2-samples-master` folder.
2. Connect your BBC Micro:bit to your computer via USB.
3. Drag and drop the `.hex` file onto the Micro:bit device in File Explorer.
4. The game will automatically run once the file is copied.

## Licensing and Attribution

The Micro:bit sample/API framework and supporting code included in this repository are distributed under the MIT License, with copyright attributed to Lancaster University. The original license is retained in `microbit-v2-samples-master/LICENSE`.

Unless otherwise stated, the Pong game code written for this project is copyright © 2026 Amer Jalabi. This includes the project-specific C++ and ARM Assembly code for the game, collision detection, and ball physics.

## Author

Amer Jalabi  
amerjalabi2005@gmail.com
