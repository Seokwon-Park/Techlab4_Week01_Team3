#pragma once
#include <string>

class FTextBuffer;
class FFont;
struct ID3D11Device;

class TextBlock
{
public:
	~TextBlock();

	//Text Buffer 생성
	void CreateTextBuffer(ID3D11Device* device, const FFont* font, const std::wstring& text, float posx, float posy);
	//TextBuffer 반환
	FTextBuffer* GetTextBuffer();

private:
	// 문자 데이터 버퍼
	FTextBuffer* TextBuffer;
};

