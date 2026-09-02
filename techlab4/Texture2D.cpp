#include "Texture2D.h"

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

void FTexture2DData::LoadFromFile(const char* filename)
{
	stbi_uc* data = stbi_load(filename, (int*)&Width, (int*)&Height, nullptr, 4);
	if (data)
	{
		Pixels.resize(Width * Height * 4);
		std::copy(data, data + Width * Height * 4, Pixels.begin());

		stbi_image_free(data);
	}
}

FTexture2D::~FTexture2D()
{
	if (ShaderResourceView)
	{
		ShaderResourceView->Release();
		ShaderResourceView = nullptr;
	}

	if (Texture)
	{
		Texture->Release();
		Texture = nullptr;
	}
}
