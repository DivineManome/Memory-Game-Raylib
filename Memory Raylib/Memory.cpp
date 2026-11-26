#include "Memory.h"
#include "raylib.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <random>
#include <string>
#include <vector>
#include <ctime>

void Memory::Main()
{
	srand((unsigned int)time(nullptr));
	InitWindow(widthHeight - 80, widthHeight, "Memory");
	Start();
	SetTargetFPS(60);
	while (!WindowShouldClose())
	{
		BeginDrawing();
		ClearBackground(GRAY);
		Update();
		EndDrawing();
	}

	CloseWindow();
}

void Memory::Start()
{
	tiles.clear();
	_pickNumberState = false;
	textOfButton = "New Game";
	int x = GAP;
	int y = GAP;

	int widthForTiles = (widthHeight - 80) - (gridSize + 1) * GAP;
	int size = widthForTiles / gridSize;

	std::vector<int> imageIndices;

	for (int i = 0; i < (gridSize * gridSize) / 2; i++)
	{
		imageIndices.push_back(i);
		imageIndices.push_back(i);
	}


	// 1,1, 2,2 3,3, 4,4, 5,5, 6,6, 7,7, 8,8
	for (int c = 0; c < gridSize; c++)
	{
		for (int r = 0; r < gridSize; r++)
		{
			int randIndex = rand() % imageIndices.size();
			int imageIndex = imageIndices[randIndex];

			MemoryTile tile(x, y, size, imageIndex);
			tiles.push_back(tile);
			imageIndices.erase(imageIndices.begin() + randIndex);

			x += GAP + size;
		}
		y += GAP + size;
		x = GAP;
	}

	float gridBottom = GAP + gridSize * (size + GAP);

	locationOfButton = { GAP, (float)gridBottom,  (float)((widthHeight - 80) - 2 * GAP), (float)(widthHeight - gridBottom - GAP) };
}

void Memory::Update()
{
	if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
	{
		if (CheckCollisionPointRec(GetMousePosition(), locationOfButton))
		{
			if (!_pickNumberState)
			{
				textOfButton = "";
				_pickNumberState = !_pickNumberState;
			}
		}
		if (!compareMode)
		{
			for (int i = 0; i < tiles.size(); i++)
				if (CheckCollisionPointRec(GetMousePosition(), tiles[i].rect))
				{
					if (tiles[i].status != Hidden) break;

					tiles[i].status = Flipped;

					if (tile1 == nullptr)
						tile1 = &tiles[i];
					else
					{
						tile2 = &tiles[i];
						compareMode = true;
						timeOfSecondClick = GetTime();
					}
					break;
				}
		}
	}


	if (compareMode)
	{
		if (GetTime() > timeOfSecondClick + WAIT_TIME)
		{
			if (tile1->number == tile2->number)
				tile1->status = tile2->status = Matched;
			else
				tile1->status = tile2->status = Hidden;

			tile1 = tile2 = nullptr;
			compareMode = false;
		}
	}

	if (_pickNumberState)
	{
		int key = GetKeyPressed();

		if (key >= KEY_ZERO && key <= KEY_NINE)
		{
			textOfButton += key;
		}
		if (IsKeyPressed(KEY_ENTER))
		{
			try
			{
				int value = std::stoi(textOfButton); // stoi succeeded
				if ((value >= 2 && value <= 6) && value % 2 == 0) // max size is 6
				{
					gridSize = value;
					Start();
				}
				else if (value < 2 || value > 6 || value % 2 != 0)
				{
					textOfButton = "New Game";
					_pickNumberState = !_pickNumberState;
				}
			}
			catch (...)
			{
				// invalid number
			}
		}
	}

	// Draw everything

	for (MemoryTile& tile : tiles)
	{
		tile.Draw();
	}

	DrawRectangleRounded(locationOfButton, 0.25, 12, RED);
	int fontSize = 20;

	int textWidth = MeasureText(textOfButton.c_str(), fontSize);

	float textX = locationOfButton.x +
		(locationOfButton.width - textWidth) / 2.0f;

	float textY = locationOfButton.y +
		(locationOfButton.height - fontSize) / 2.0f;

	DrawText(textOfButton.c_str(), textX, textY, fontSize, WHITE);
}