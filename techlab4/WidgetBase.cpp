#include "WidgetBase.h"
#include "TextBlock.h"
#include "FontManager.h"
#include "FTextRenderer.h"


void WidgetBase::Init(const std::vector<TextBlockData>& pTextBlockDatas)
{
	TextBlockDatas = pTextBlockDatas;

	//개수대로 생성
	for (TextBlockData TextBlockData : TextBlockDatas)
	{
		//새로운 TextBlock 생성 후 버퍼 생성
		TextBlock* NewBlock = new TextBlock();
		NewBlock->CreateTextBuffer(FontManager::GetInstance().GetTextRenderer()->GetDevice(), FontManager::GetInstance().GetFontData(),
								   TextBlockData.Text, TextBlockData.posX, TextBlockData.posY);

		Blocks.push_back(NewBlock);
	}
	
}

void WidgetBase::Update(float dt)
{
}

void WidgetBase::Render(FTextRenderer* textrenderer)
{
	//블록 순회하면서 렌더러에 버퍼 전달
	for (TextBlock* ElemTextBlock : Blocks)
	{
		textrenderer->Render(FontManager::GetInstance().GetTextRenderer()->GetDeviceContext(), *ElemTextBlock->GetTextBuffer());
	}
	
}

int WidgetBase::GetSelectedID() const
{
	return 0;
}
