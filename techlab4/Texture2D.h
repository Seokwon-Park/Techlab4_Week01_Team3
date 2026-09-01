#pragma once

#include <d3d11.h>
#include <cstdint>
#include <vector>

struct FTexture2DData
{
	void LoadFromFile(const char* filename);

	unsigned int Width;
	unsigned int Height;
	std::vector<uint8_t> Pixels;
};

class URenderer;

class FTexture2D
{
public:
	FTexture2D() = default;
	~FTexture2D() = default;

	friend class URenderer;
private:
	ID3D11Texture2D* Texture;
	ID3D11ShaderResourceView* ShaderResourceView;
};