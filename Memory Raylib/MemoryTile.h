#pragma once
#include "raylib.h"
#include <string>

enum MemoryTileStatus {
	Hidden,
	Flipped,
	Matched
};

class MemoryTile
{
public:
	Rectangle rect;
	int number = 13;
	MemoryTileStatus status = Hidden; // default all are hidden
	Texture2D _tex;

	MemoryTile(float x, float y, float size, int num)
	{
		rect = Rectangle{ x, y, size, size };
		_tex = LoadTexture(TextFormat("Resources/%d.png", num));
		this->number = num;
	}

	void Draw() {
		int txtHeight = 40;
		std::string txt = "?";
		Color tileColor = ORANGE;

		switch (status)
		{
		case Hidden: break;

		case Flipped:
			tileColor = WHITE; txt = "";
			break;

		case Matched:
			tileColor = GREEN; txt = "";
			break;
		}

		DrawRectangleRounded(rect, 0.25, 12, tileColor);
		if (status != Flipped)
		{
			int txtWidth = MeasureText(txt.c_str(), txtHeight);
			int txtX = rect.x + rect.width / 2 - (float)txtWidth / 2;
			int txtY = rect.y + rect.height / 2 - (float)txtHeight / 2;
			DrawText(txt.c_str(), txtX, txtY, txtHeight, BLACK);
		}
		if (status == Flipped || status == Matched) 
		{ 
			int texX = rect.x + rect.width / 2 - (float)_tex.width / 2;
			int texY = rect.y + rect.height / 2 - (float)_tex.height / 2;
			DrawTexturePro(
				_tex,
				{ 0, 0, (float)_tex.width, (float)_tex.height },
				rect,
				{ 0, 0 },
				0,
				WHITE
			);
		}
	}
};