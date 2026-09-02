#include "GameManager.h"
#include "URenderer.h"
#include "IGameState.h"
#include "MainMenuState.h"
#include "PlayState.h"
#include "GameOverState.h"
#include "CreditState.h"

#include <cassert>
#include <iostream>

#include "Input.h"
#include "KeyCode.h"

GameManager::GameManager()
{
	//처음 시작하면 메인 메뉴
	CurrentState = new MainMenuState();
	CurrentState->Init();

	//렌더러 생성 여기서??
}

GameManager::~GameManager()
{
	if (CurrentState != nullptr)
	{
		delete CurrentState;
	}
}

void GameManager::Update(float t)
{
	if (!CurrentState) return;

	
	if (FInput::IsKeyDown(EKeyCode::Num1))
	{
		ChangeState(EGameState::MainMenu);
	}
	else if (FInput::IsKeyDown(EKeyCode::Num2))
	{
		ChangeState(EGameState::Playing);
	}
	else if (FInput::IsKeyDown(EKeyCode::Num3))
	{
		ChangeState(EGameState::GameOver);
	}
	else if (FInput::IsKeyDown(EKeyCode::Num4))
	{
		ChangeState(EGameState::Credit);
	}
	

	//현재 스테이트를 업데이트한다.
	CurrentState->Update(t);

}

void GameManager::Render(URenderer& renderer)
{
	if (!CurrentState) return;

	CurrentState->Render(renderer);
}

void GameManager::ChangeState(EGameState NewState)
{
	//기존 스테이트에 Exit 호출로 불필요한 객체들은 제거한다.
	//새로운 스테이트를 할당하고 Init으로 초기화한다.

	if (CurrentState && CurrentState->GetStateType() != NewState)
	{
		printf("Current State is %s, New State is %s\n", ToString(CurrentState->GetStateType()), ToString(NewState));
		//존재한다면 Exit 호출
		CurrentState->Exit();

		//Current State 제거
		delete CurrentState;
		CurrentState = nullptr;

		switch (NewState)
		{
			case EGameState::MainMenu:
				CurrentState = new MainMenuState();				
				break;
			case EGameState::Playing:
				//Player State로 변환
				CurrentState = new PlayState();
				break;
			case EGameState::GameOver:
				CurrentState = new GameOverState();
				break;
			case EGameState::Credit:
				CurrentState = new CreditState();
				break;
			default:
				break;
		}

		//이게 false면 중단
		assert(CurrentState != nullptr && "Change State 생성 실패");

		//새로운 State 초기화
		CurrentState->Init();
		std::cout << "state 전환 완료" << std::endl;
	}

	
}

void GameManager::MakeGameOver()
{
	//누가 이겼는지 표시 필요함.

	ChangeState(EGameState::GameOver);
}
