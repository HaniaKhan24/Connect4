# Connect 4 Game

A classic Connect 4 game built with C++ and SFML (Simple and Fast Multimedia Library). This is a two-player graphical implementation of the popular board game where players take turns dropping colored tokens into a 7-column, 6-row grid, aiming to connect four tokens in a row horizontally, vertically, or diagonally.

## Features

- **Two-Player Gameplay**: Red and Yellow tokens for Player 1 and Player 2
- **Graphical User Interface**: Built with SFML for smooth graphics and responsive controls
- **Win Detection**: Automatic detection of winning conditions (horizontal, vertical, and diagonal)
- **Interactive Menu**: Welcome screen with visual introduction
- **Game States**: Menu, Play, and Game Over states
- **Cursor Preview**: Shows the current player's token color as a preview before dropping

## Game Rules

- Players alternate turns dropping tokens into any of the 7 columns
- Tokens fall to the lowest available position in the chosen column
- First player to connect 4 tokens in a row (horizontally, vertically, or diagonally) wins
- Columns that are full cannot accept more tokens

## Requirements

- **C++ Compiler** (supporting C++11 or later)
- **SFML 2.x** (Simple and Fast Multimedia Library)
- **Windows** (optimized for Windows, uses `.win` Makefile)

### Dependencies
- SFML Graphics module
- SFML Window module
- SFML System module
- OpenAL32 (audio support)

## Building & Running

### Using MinGW and Makefile (Windows)
```bash
make -f Makefile.win
```

Then run the executable:
```bash
connect 4.exe
```

### Manual Compilation
```bash
g++ -c main.cpp -o main.o
g++ main.o -o connect4 -lsfml-graphics -lsfml-window -lsfml-system -lopenal32
```

## How to Play

1. **Launch the game** by running `connect 4.exe`
2. **Click the screen** to start playing from the menu
3. **Click on a column** (1-7) to drop your token
4. **First to 4 in a row wins!**
   - Horizontal alignment
   - Vertical alignment
   - Diagonal alignment (both directions)

## Game Board

- **Dimensions**: 7 columns × 6 rows
- **Token Size**: 35px radius with black outline
- **Cell Size**: 90px × 90px

## Controls

- **Mouse Click** on a column to drop a token
- **Click Screen** at menu to start the game
- **Close Window** to exit

## Color Scheme

- **Player 1 (Red)**: First player's tokens
- **Player 2 (Yellow)**: Second player's tokens
- **Board Background**: Blue
- **Empty Cells**: White with black outline

## Project Structure

```
connect 4.exe           # Compiled executable
main.cpp                # Main game source code
Arial.ttf               # Font file for text rendering
welcome.png             # Menu splash image
Makefile.win            # Build configuration for Windows
connect 4.dev           # Dev project file
connect 4.layout        # Layout configuration
```

## Technical Details

### Game Board State
- Stored in a 6×7 integer array
- 0 = empty, 1 = Player 1 token, 2 = Player 2 token

### Win Checking Algorithm
The game checks for four-in-a-row patterns in:
- All horizontal positions
- All vertical positions
- All diagonal-down positions (top-left to bottom-right)
- All diagonal-up positions (top-right to bottom-left)

### Current Player
Players alternate automatically after each valid move
- Player 1 always goes first
- The current player's token color is shown as a cursor preview

## Future Enhancements

- AI opponent for single-player mode
- Score tracking and statistics
- Undo move functionality
- Networked multiplayer support
- Sound effects and animations
- Difficulty levels for AI

## License

This project is for educational purposes. Feel free to modify and enhance it as needed.

## Author

Developed as a fun graphical implementation of the classic Connect 4 board game.

---

**Enjoy the game!**
