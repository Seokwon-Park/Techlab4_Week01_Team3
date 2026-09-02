#include "BrickMap.h"

BrickMap::BrickMap()
{

}

void BrickMap::LoadMap(std::string mapName)
{
	std::string filePath = "Map/" + mapName;
	std::ifstream file(filePath);
	if (!file.is_open())
	{
		std::cerr << "Failed to open map file: " << filePath << std::endl;
		return;
	}
	std::string line;
	int row = 0;
	while (std::getline(file, line))
	{
		if (row == 0)
		{
			width = line.length();
			height = 1;
			row++;
			continue;
		}
		height++;
	}
	file.clear();
	file.seekg(0, std::ios::beg);
	//brickMat = new UBrick * [width * height];
	brickMat.resize(width * height);
	float brickWidth = Config::Brick::brickWidth;
	float brickHeight = Config::Brick::brickHeight;
	FVector brickStartLocation;
	// TODO:: brick 크기 변할때 birck map 크기도 변해야함. 현재는 하드코딩
	brickStartLocation.x = -width * brickWidth / 2.0f + (brickWidth / 2.0f);
	brickStartLocation.y = height * brickHeight / 2.0f - (brickHeight / 2.0f);
	row = 0;
	while (std::getline(file, line))
	{
		for (int col = 0; col < width; col++)
		{
			char brickTypeChar = line[col];
			int brickType = brickTypeChar - '0';
			if (brickType > 0)
			{
				FVector location(brickStartLocation.x + col * brickWidth, brickStartLocation.y - row * brickHeight, 0.0f);
				UBrick* newBrick = new UBrick(location, brickWidth, brickHeight, brickType);
				brickMat[row * width + col] = newBrick;
			}
			else
			{
				brickMat[row * width + col] = nullptr;
			}
		}
		row++;
	}
	file.close();
}

BrickMap::~BrickMap()
{
	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
		{
			if (GetBrick(i, j))
				EraseBrick(i, j);
		}
	}
}

UBrick *BrickMap::GetBrick(int brickRow, int brickCol)
{
	UBrick* brick = brickMat[brickRow * width + brickCol];
	if (brick)
		return (brick);
	else
		return (nullptr);
}

void BrickMap::EraseBrick(int brickRow, int brickCol)
{
	delete brickMat[brickRow * width + brickCol];
	brickMat[brickRow * width + brickCol] = nullptr;
}

