#include "CreditState.h"
#include "WidgetBase.h"
#include "FontManager.h"

#include <iostream>

CreditState::CreditState()
{
	Widget = nullptr;
}

CreditState::~CreditState()
{
	if (Widget)
	{
		delete Widget;
		Widget = nullptr;
	}
}

void CreditState::Init(URenderer& renderer)
{
	std::cout << "this is Credit" << std::endl;

	Widget = new WidgetBase();

	std::vector<TextBlockData> CreditData = {
		{L"Credit State", -60, 400},
		{L"박석원", -50, 300},
		{L"박서진", -50, 200},
		{L"조영호", -50, 100},
		{L"조혁", -50, 0},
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
	if (Widget)
	{
		Widget->Release();
	}
}

void CreditState::Pause(bool pPause)
{
}
