# Xonix Game

A classic Xonix game implementation in C++ using SFML library. This is a programming fundamentals project that demonstrates basic game development concepts using functional programming approach.

## Features

- Single player and two-player modes
- Three difficulty levels
- Score tracking system
- High score saving
- Sound effects and background music
- Modern UI with menus

## Requirements

- C++ compiler (GCC/G++ recommended)
- SFML library
- CMake (optional, for building)

## Building the Game

### Using CMake (Recommended)

```bash
mkdir build
cd build
cmake ..
make
```

### Using G++ directly

```bash
g++ game.cpp -o game -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio
```

## Controls

### Player 1
- Arrow keys for movement

### Player 2 (in two-player mode)
- W: Up
- S: Down
- A: Left
- D: Right

## Game Rules

1. Move around the grid to create trails
2. Complete loops to capture areas
3. Avoid enemies
4. Score points by capturing areas
5. Game ends when an enemy touches your trail

## Project Structure

- `game.cpp` - Main game source code
- `images/` - Game graphics
- `arial.ttf` - Font file
- `Effect.wav` - Sound effects
- `Music.ogg` - Background music
- `Top5.txt` - High scores file

## License

This project is open source and available under the MIT License.

## Game Features

- Single and two-player modes
- Multiple difficulty levels (Easy, Medium, Hard, Continuous)
- Enemy movement with collision detection
- Territory capturing mechanics
- Power-up system
- Score tracking and high score saving

## Setup Instructions for Windows

### Option 1: Using Pre-compiled Binary (Easiest)

1. **Download the game package**:
   - Download the pre-compiled game package from the releases section
   - Extract all files to a folder on your computer

2. **Run the game**:
   - Double-click on `xonix.exe` to start the game
   - If you get errors about missing DLLs, make sure all the DLL files from the SFML bin directory are in the same folder as the game

### Option 2: Automatic Setup (Easy)

1. **Run the easy setup script**:
   - Double-click on `easy_setup.bat`
   - The script will download SFML, copy the necessary DLL files, and prepare the game for running
   - Download the pre-compiled xonix.exe when prompted

2. **Run the game**:
   - Double-click on `xonix.exe` or use `run_xonix.bat`

### Option 3: Manual Setup (Advanced)

If you want to compile the game yourself:

1. **Install MinGW (C++ Compiler)**:
   - Download MinGW from: https://sourceforge.net/projects/mingw-w64/
   - Install to a simple path like `C:\mingw64`
   - Add to PATH: `C:\mingw64\bin`

2. **Install SFML**:
   - Download SFML 2.6.1 for GCC MinGW from: https://www.sfml-dev.org/download/sfml/2.6.1/
   - Extract to `C:\SFML`

3. **Compile the game**:
   ```
   g++ -c game.cpp -I C:/SFML/include
   g++ game.o -o xonix.exe -L C:/SFML/lib -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio
   ```

4. **Copy SFML DLLs**:
   - Copy all DLL files from `C:\SFML\bin` to the same directory as your `xonix.exe`

## Game Controls

- **Arrow Keys**: Move the player
- **Escape**: Exit the game
- **Space**: Pause/Resume game
- **P**: Use powerup (when available)

## Troubleshooting

1. **Missing DLL errors**:
   - Make sure all SFML DLL files are in the same directory as the game executable

2. **Black screen or no graphics**:
   - Ensure your graphics drivers are up to date
   - Check that all game resource files (images, fonts) are in the correct locations

3. **Compilation errors**:
   - Verify MinGW is properly installed and in your PATH
   - Confirm SFML paths are correct in your compilation commands

## Manual Compilation Command

```
g++ -c game.cpp -I C:/SFML/include
g++ game.o -o xonix.exe -L C:/SFML/lib -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio
```

Ensure the paths to SFML match your installation location.

## Game Overview

Xonix is a classic arcade game where players control a character to capture territory by drawing lines. The objective is to fill at least 75% of the game area while avoiding enemies that move around the screen. If enemies hit the lines that the player is drawing, they lose a life.

## Gameplay Tips

- Complete shapes quickly to maximize score
- Use power-ups strategically when multiple enemies approach your trail
- In two-player mode, coordinate with your partner to trap enemies
- Watch out for speed increases in continuous mode 