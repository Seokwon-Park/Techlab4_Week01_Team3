#include "PlayState.h"
#include "GameManager.h"
#include "EGameState.h"
#include "WidgetBase.h"
#include "FontManager.h"

#include <iostream>

PlayState::PlayState()
{
	Widget = nullptr;
}

PlayState::~PlayState()
{
}

void PlayState::Init()
{
	std::cout << "this is PlayStae" << std::endl;

	Widget = new WidgetBase();

	std::vector<TextBlockData> PlayStateData = {
		{L"HP", 0, 400},
		{L"Play State", 0, 400},
	};

	Widget->Init(PlayStateData);
}

void PlayState::Update(float t)
{
}

void PlayState::Render(URenderer& renderer)
{
	if (!Widget) return;

	//위젯에 렌더 전달
	Widget->Render(FontManager::GetInstance().GetTextRenderer());
}

void PlayState::Exit()
{
	if (Widget)
	{
		Widget->Release();
	}
}

void PlayState::Pause(bool pPause)
{
}

//GameManager에게 ChangeState를 호출하는 예시 함수
void PlayState::CallChangeState()
{
	//게임 오버로 스테이트를 바꾸는 호출 방법
	GameManager::GetInstance().ChangeState(EGameState::GameOver);
}

