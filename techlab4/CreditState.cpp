#include "CreditState.h"
#include "WidgetBase.h"
#include "FontManager.h"
#include "GameManager.h"

#include "Input.h"
#include "KeyCode.h"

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
		{L"Credit State", -95, 100, 0.f, 0.f, 3.f},
		{L"박석원", -50, 100, 0.f, 0.f, 1.5f},
		{L"박서진", -50, 0, 0.f, 0.f, 1.5f},
		{L"조영호", -50, -100, 0.f, 0.f, 1.5f},
		{L"조 혁", -50, -200, 0.f, 0.f, 1.5f}, 
	};

	Widget->Init(CreditData);
}

void CreditState::Update(float t)
{
	//선택
	if (FInput::IsKeyPressed(EKeyCode::Space))
	{
		GameManager::GetInstance().ChangeState(EGameState::MainMenu);
	}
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
