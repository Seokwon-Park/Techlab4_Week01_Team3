#include "TextBlock.h"
#include "FTextBuffer.h"
#include "FFont.h"
#include <d3d11.h>
#include <DirectXMath.h>
#include <string>

TextBlock::~TextBlock()
{
	if (TextBuffer)
	{
		delete TextBuffer;
		TextBuffer = nullptr;
	}
}

void TextBlock::CreateTextBuffer(ID3D11Device * device, const FFont * font, const std::wstring & text, float posx, float posy)
{
	if (TextBuffer)
	{
		//존재한다면 초기화
		TextBuffer->ClearBuffer();
	}

	TextBuffer = new FTextBuffer();
	//버퍼 생성
	TextBuffer->Create(device,
					   *font,
					   text,
					   posx, posy);


}

FTextBuffer* TextBlock::GetTextBuffer()
{
	return TextBuffer;
}

DirectX::XMFLOAT2 TextBlock::GetOffset() const
{
	return DirectX::XMFLOAT2(offsetx, offsety);
}

void TextBlock::SetOffset(float pOffsetX, float pOffsetY)
{
	offsetx = pOffsetX;
	offsety = pOffsetY;
}

float TextBlock::GetScale() const
{
	return scale;
}

void TextBlock::SetScale(float pScale)
{
	scale = pScale;
}
