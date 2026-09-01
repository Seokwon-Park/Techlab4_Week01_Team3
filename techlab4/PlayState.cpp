#include "PlayState.h"
#include "GameManager.h"
#include "EGameState.h"

#include <iostream>

PlayState::PlayState()
{
}

PlayState::~PlayState()
{}

void PlayState::Init()
{
	std::cout << "this is PlayStae" << std::endl;
}

void PlayState::Update(float t)
{}

void PlayState::Render(URenderer & renderer)
{
}

void PlayState::Exit()
{}

void PlayState::Pause(bool pPause)
{}

//GameManager에게 ChangeState를 호출하는 예시 함수
void PlayState::CallChangeState()
{
	//게임 오버로 스테이트를 바꾸는 호출 방법
	GameManager::GetInstance().ChangeState(EGameState::GameOver);
}

