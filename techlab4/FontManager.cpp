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

	/*Font->LoadFromFile(
		"./Resource/Text/TestFont.fnt");*/

	std::string Tfilepath = ExeFilePath + SingleFontTextureFilePath;
	std::filesystem::path p(Tfilepath);
	std::wstring wFilepath = p.wstring();
	
	//텍스처로드
	TextRenderer->LoadFontTexture(
		device, wFilepath.c_str());

	/*TextRenderer->LoadFontTexture(
		device,
		L"./Resource/Text/TestFont_0.tga");*/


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


