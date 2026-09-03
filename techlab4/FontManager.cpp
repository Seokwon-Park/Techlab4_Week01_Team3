#include "FontManager.h"
#include "FTextRenderer.h"
#include "FFont.h"
#include "Util.h"

#include <cassert>
#include <string>
#include <filesystem>

#include <d3d11.h>
#include <DirectXMath.h>

FontManager::~FontManager()
{
	if (FontData)
	{
		delete FontData;
		FontData = nullptr;
	}
}

void FontManager::Initialize(ID3D11Device* device, ID3D11DeviceContext* deviceContext, int ScreenWidth, int ScreenHeight)
{
	std::string ExeFilePath = GetExeDirectory();
	FntFilePath = ExeFilePath + FntFilePath;

	//fnt 파일 로드
	FontData = new FFont();
	FontData->LoadFromFile(FntFilePath);

	
	for (int page = 0; page < FontData->GetPageCount(); ++page)
	{
		std::filesystem::path exePath(ExeFilePath);
		std::filesystem::path texPath = exePath / "Resource" / "Text" / ("Hangle_Eng_Num_" + std::to_string(page) + ".tga");
		std::wstring wideTexturePath = texPath.wstring();

		// 디버그 출력(런타임 확인용)
		OutputDebugStringA((std::string("Trying texture: ") + texPath.string() + "\n").c_str());

		// 파일 존재 확인
		if (!std::filesystem::exists(texPath))
		{
			OutputDebugStringA("Texture file not found\n");
			return;
		}

		// 텍스처 로드
		if (!TextRenderer->LoadFontTexture(device, page, wideTexturePath.c_str()))
		{
			OutputDebugStringA("LoadFontTexture failed\n");
			return;
		}

	}

	//렌더러 초기화
	TextRenderer->Initialize(
		device,
		deviceContext,
		ScreenWidth,
		ScreenHeight);
}

void FontManager::Render(ID3D11DeviceContext* deviceContext)
{
}

void FontManager::SetTextRenderer(FTextRenderer* pTextRenderer)
{
	if (pTextRenderer == nullptr) return;
	TextRenderer = pTextRenderer;
}

void FontManager::SetFntFilePath(const std::string& pPath)
{
	FntFilePath = pPath;
}

void FontManager::SetSingleFontTextureFilePath(const std::string& pPath)
{
	SingleFontTextureFilePath = pPath;
}

FFont* FontManager::GetFontData() const
{
	return FontData;
}

FTextRenderer* FontManager::GetTextRenderer() const
{
	return TextRenderer;
}


