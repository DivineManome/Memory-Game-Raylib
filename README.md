# Memory Game

A simple memory matching game built with **C++** and **Raylib**.

<img width="712" height="790" alt="MemoryGame" src="https://github.com/user-attachments/assets/9f99e24a-2278-4bc2-99d2-90ccae5d1d2f" />

Flip tiles, find matching pairs, and clear the board. The game supports multiple grid sizes and uses Minecraft item textures as card faces.

## Features

- Randomized board generation
- Image-based matching cards
- Adjustable grid sizes
- Mouse-based gameplay
- Built entirely in C++ using Raylib

## Controls

- **Left Click** - Flip a card
- **Left Click "New Game"** - Enter a new grid size
- **Number Keys** - Type the desired grid size
- **Enter** - Confirm grid size

## Supported Grid Sizes

| Grid Size | Pairs |
|------------|------------|
| 2 × 2 | 2 |
| 4 × 4 | 8 |
| 6 × 6 | 18 |

The maximum board size is currently limited by the number of available card images.

## How to Build

### Requirements

- C++17 or newer
- Raylib

### Build

Open the project in Visual Studio and build normally.

## Resource Folder

Images must be placed inside:

```text
Resources/
├── 0.png
├── 1.png
├── 2.png
├── ...
```

Each image represents one matching pair in the game.

## Gameplay

1. Click a hidden tile to reveal it.
2. Click another tile.
3. If both tiles match, they remain visible.
4. If they do not match, they are hidden again after a short delay.
5. Match all pairs to clear the board.

## Future Improvements

- Move counter
- Game timer
- High-score system
- Sound effects
- Card-flip animations
- Additional themes

## Screenshots

Add screenshots or GIFs here:

```text
screenshots/gameplay.png
```

## Copyright & Attribution

This project uses Minecraft item textures for educational and non-commercial purposes.

Minecraft and all related assets are owned by Mojang Studios and Microsoft. The Minecraft textures included with this project are not created by the author of this repository.

If you plan to redistribute, publish, or commercialize this project, ensure that your use of Minecraft assets complies with Mojang's Terms of Use and Asset Usage Guidelines.

## License

This project's source code is licensed under the MIT License unless otherwise stated.

Minecraft textures are **not covered** by the MIT License and remain the property of Mojang Studios.
