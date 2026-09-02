#include "FontManager.h"
#include "FTextRenderer.h"
#include "FFont.h"
#include "Util.h"

#include <cassert>
#include <string>
#include <filesystem>


void FontManager::Initialize(ID3D11Device* device, ID3D11DeviceContext* deviceContext, int ScreenWidth, int ScreenHeight)
{
	assert(Font != nullptr);

	std::string ExeFilePath = GetExeDirectory();
	FntFilePath = ExeFilePath + FntFilePath;

	//fnt 파일 로드
	Font->LoadFromFile(FntFilePath);

	/*Font->LoadFromFile(
		"./Resource/Text/TestFont.fnt");*/

    assert(TextRenderer != nullptr);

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
