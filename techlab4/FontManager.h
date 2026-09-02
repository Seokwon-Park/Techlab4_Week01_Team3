#pragma once

#include <string>
#include <vector>

class FTextRenderer;
class FFont;
class FTextBuffer;
struct ID3D11Device;
struct ID3D11DeviceContext;

class FontManager
{
public:

    //싱글톤 생성
    static FontManager& GetInstance()
    {
        static FontManager instance;
        return instance;
    }

    //복사 생성자 막기
    FontManager(const FontManager&) = delete;
    FontManager& operator=(const FontManager&) = delete;


	void Initialize(
		ID3D11Device* device,
		ID3D11DeviceContext* deviceContext, int ScreenWidth=1600, int ScreenHeight=900
	);

    void Render(
        ID3D11DeviceContext* deviceContext
    );

    //텍스트 렌더러 세터
    void SetTextRenderer(FTextRenderer* pTextRenderer);

    //파일 경로 세터
    void SetFntFilePath(const std::string& pPath);
    void SetSingleFontTextureFilePath(const std::string& pPath);

    //폰트 게터
    FFont* GetFontData()const;

    //텍스트 렌더러 가져오기
    FTextRenderer* GetTextRenderer()const;

private:
    //생성 소멸자 private
    FontManager() = default;
    ~FontManager();

    // 폰트 데이터
    
    FFont* FontData = nullptr;
    FTextRenderer* TextRenderer = nullptr;
    FTextBuffer* TextBuffer = nullptr;
    //fnt 파일 경로
    std::string FntFilePath;

    //테스트용 한장의 이미지 파일 경로
    std::string SingleFontTextureFilePath;

    //여러장의 폰트 이미지
    std::vector<std::string> FontTextureFilePaths;

    // 텍스트 렌더러
   // FTextRenderer* TextRenderer;

    // 나중에 실제 문자열을 담을 버퍼
   // FTextBuffer* TextBuffer;
};
