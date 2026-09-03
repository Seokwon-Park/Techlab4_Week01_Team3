#include "WidgetBase.h"
#include "TextBlock.h"
#include "FontManager.h"
#include "FTextRenderer.h"
#include "GameManager.h"

#include "AudioSystem.h"

#include <iostream>

WidgetBase::~WidgetBase()
{
	Release();
}


void WidgetBase::Init(const std::vector<TextBlockData>& pTextBlockDatas)
{
	TextBlockDatas = pTextBlockDatas;

	//개수대로 생성
	for (TextBlockData TextBlockData : TextBlockDatas)
	{
		//새로운 TextBlock 생성 후 버퍼 생성
		TextBlock* NewBlock = new TextBlock();
		NewBlock->SetOffset(TextBlockData.offsetx, TextBlockData.offsety);
		NewBlock->SetScale(TextBlockData.scale);
		NewBlock->CreateTextBuffer(FontManager::GetInstance().GetTextRenderer()->GetDevice(), FontManager::GetInstance().GetFontData(),
								   TextBlockData.Text, TextBlockData.posX, TextBlockData.posY);

		Blocks.push_back(NewBlock);
	}

	SelectedBlock = Blocks[0];
	SelectedIndex = 0;
}

void WidgetBase::Update(float dt)
{
}

void WidgetBase::Render(FTextRenderer* textrenderer)
{
	//블록 순회하면서 렌더러에 버퍼 전달
	for (TextBlock* ElemTextBlock : Blocks)
	{

		/*if (ElemTextBlock == SelectedBlock)
		{
			float offsetValue = ((float)SelectedIndex - 1.f) * 50.f;
			textrenderer->UpdateOffsetDrawConstantData(DirectX::XMFLOAT2(0.f, offsetValue));
		}*/
		textrenderer->UpdateOffsetDrawConstantData(DirectX::XMFLOAT2(ElemTextBlock->GetOffset()));
		textrenderer->UpdateScaleDrawConstantData(ElemTextBlock->GetScale());
		textrenderer->Render(FontManager::GetInstance().GetTextRenderer()->GetDeviceContext(), *ElemTextBlock->GetTextBuffer());
	}
	
}

int WidgetBase::GetSelectedID() const
{
	return 0;
}

void WidgetBase::Release()
{
	if (!Blocks.empty())
	{
		for (TextBlock* Elem : Blocks)
		{
			delete Elem;
		}
		Blocks.clear();
	}
}

void WidgetBase::AddTextBlock(TextBlock* NewBlock, TextBlockData& BlockData)
{
	NewBlock->CreateTextBuffer(FontManager::GetInstance().GetTextRenderer()->GetDevice(), FontManager::GetInstance().GetFontData(),
							   BlockData.Text, BlockData.posX, BlockData.posY);

	Blocks.push_back(NewBlock);
}

void WidgetBase::UpdateSelectedCursor(int plusindex)
{
	UAudioSystem::PlaySFX("MenuSelect");
	//Blocks[2]
	//Blocks[SelectedIndex]->SetOffset(0.f, 0.f);
	SelectedIndex = SelectedIndex == 0 ? 1 : 0;
	SelectedBlock = Blocks[SelectedIndex];
	//Blocks[SelectedIndex]->SetOffset(0.f, SelectedIndex * -50.f);
	Blocks[2]->SetOffset(0.f, SelectedIndex * -100.f);

}

void WidgetBase::ClickMainMenuSpaceBar()
{
	UAudioSystem::PlaySFX("Pick");
	if (SelectedIndex == 0)
	{
		GameManager::GetInstance().ChangeState(EGameState::Playing);
	}
	else
	{
		PostQuitMessage(0);
	}
}
