#pragma once
#include <vector>
#include "raylib.h"
#include "MemoryTile.h"
#include <string>

using namespace std;

class Memory
{
public:

#define GAP 16 
#define WAIT_TIME 0.5 


	vector<MemoryTile> tiles;

	int gridSize = 2; // 2 - 6
	int widthHeight = 800;
	MemoryTile* tile1 = nullptr;
	MemoryTile* tile2 = nullptr;

	bool compareMode = false;
	float timeOfSecondClick = -1.0f; // this is when the second click landed
	Rectangle locationOfButton = {0,0,0,0};

	bool _pickNumberState = false;

	string textOfButton = "New Game";

	void Main(); // the Raylib stuff
	void Start(); // where starting stuff goes
	void Update(); // frame by frame calculation
};