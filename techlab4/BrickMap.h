#pragma once
#include "UBrick.h"
#include "Config.h"
#include <string>
#include <iostream>
#include <fstream>
#include <vector>

class BrickMap
{
	public:
		BrickMap();
		BrickMap(std::string mapName);
		~BrickMap();

		int width;
		int height;

		void LoadMap(std::string mapName);
		UBrick *GetBrick(int brickRow, int brickcol);
		void EraseBrick(int brickRow, int brickCol);
private:
		std::vector<UBrick*> brickMat;


};
