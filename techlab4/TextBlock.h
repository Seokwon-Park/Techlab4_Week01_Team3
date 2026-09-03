#pragma once
#include <string>
#include <DirectXMath.h>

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
	
	DirectX::XMFLOAT2 GetOffset()const;
	void SetOffset(float pOffsetX, float pOffsetY);
	float GetScale()const;
	void SetScale(float pScale);

private:
	// 문자 데이터 버퍼
	FTextBuffer* TextBuffer;

	float offsetx = 0.f;
	float offsety = 0.f;
	float scale = 1.f;
};

