#include "CreditState.h"
#include "WidgetBase.h"
#include "FontManager.h"

#include <iostream>

CreditState::CreditState()
{
}

CreditState::~CreditState()
{
}

void CreditState::Init()
{
	std::cout << "this is Credit" << std::endl;

	Widget = new WidgetBase();

	std::vector<TextBlockData> CreditData = {
		{L"Credit State", 0, 400},
	};

	Widget->Init(CreditData);
}

void CreditState::Update(float t)
{
}

void CreditState::Render(URenderer& renderer)
{
	if (!Widget) return;

	//위젯에 렌더 전달
	Widget->Render(FontManager::GetInstance().GetTextRenderer());
}

void CreditState::Exit()
{
}

void CreditState::Pause(bool pPause)
{
}
