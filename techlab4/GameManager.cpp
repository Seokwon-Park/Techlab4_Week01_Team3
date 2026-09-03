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

#include "URenderer.h"


void GameManager::SetObjRenderer(URenderer* renderer)
{
	if (renderer == nullptr) return;

	ObjRenderer = renderer;
}

void GameManager::LoadTexture(const char* Name, const char* FileName)
{
	FTexture2DData data;
	data.LoadFromFile(FileName);
	Textures[Name] = ObjRenderer->CreateTexture2D(data);
}

GameManager::GameManager()
{
	//처음 시작하면 메인 메뉴
	CurrentState = new MainMenuState();
	//CurrentState->Init(*ObjRenderer); 

	//렌더러 생성 여기서??
}

GameManager::~GameManager()
{
	for (auto& [Name, Texture] : Textures)
	{
		delete Texture;
	}
	Textures.clear();

	if (CurrentState != nullptr)
	{
		delete CurrentState;
	}
}

void GameManager::Init(bool* bExit)
{
	bIsExit = bExit;

	const char* BrickColors[] =
	{
		"Brown",
		"Blue",
		"Cyan",
		"Gray",
		"Green",
		"Lime",
		"Orange",
		"Purple",
		"Red",
		"Yellow"
	};

	for (const char* Color : BrickColors)
	{
		std::string Normal = "brick_" + std::string(Color) + "_normal";
		std::string Cracked = "brick_" + std::string(Color) + "_cracked";

		LoadTexture(std::string(Color).c_str(), ("Image/" + Normal + ".png").c_str());
		LoadTexture(("Cracked" + std::string(Color)).c_str(), ("Image/" + Cracked + ".png").c_str());
	}

	LoadTexture("BG", "Image/BG.jpg");
	LoadTexture("Title", "Image/Title.jpeg");
	LoadTexture("Bar", "Image/Bar.png");
	LoadTexture("BarSero", "Image/BarSero.png");
	LoadTexture("BrickSero", "Image/BrickSero.png");

	
	Sounds["BGM"] = UAudioSystem::CreateAudioClip("Audio/BGM.mp3", "BGM");
	Sounds["Title"] = UAudioSystem::CreateAudioClip("Audio/Title.mp3", "Title");
	Sounds["BallBrick"] = UAudioSystem::CreateAudioClip("Audio/BallBrick.wav", "BallBrick");
	Sounds["BallDead"] = UAudioSystem::CreateAudioClip("Audio/BallDead.wav", "BallDead");
	Sounds["BarBall"] = UAudioSystem::CreateAudioClip("Audio/BarBall.wav", "BarBall");
	Sounds["BallBar"] = UAudioSystem::CreateAudioClip("Audio/BallBar.wav", "BallBar");
	Sounds["KingDead"] = UAudioSystem::CreateAudioClip("Audio/KingDead.wav", "KingDead");
	Sounds["PlayerDamage"] = UAudioSystem::CreateAudioClip("Audio/PlayerDamage.wav", "PlayerDamage");
	Sounds["Break"] = UAudioSystem::CreateAudioClip("Audio/Break.mp3", "Break");
	Sounds["EndGame"] = UAudioSystem::CreateAudioClip("Audio/EndGame.mp3", "EndGame");
	Sounds["MenuSelect"] = UAudioSystem::CreateAudioClip("Audio/MenuSelect.wav", "MenuSelect");
	Sounds["Pick"] = UAudioSystem::CreateAudioClip("Audio/Pick.wav", "Pick");

	//처음 시작하면 메인 메뉴
	CurrentState = new MainMenuState();
	CurrentState->Init(*ObjRenderer);
}

void GameManager::Update(float t)
{
	if (!CurrentState) return;

	//테스트를 위한 임시 키
	//1 : MainMenu State로 전환
	//2 : Play State로 전환
	//3 : GameOver State로 전환
	//4 : Credit State로 전환
	if (FInput::IsKeyPressed(EKeyCode::Num1))
	{
		ChangeState(EGameState::MainMenu);
	}
	else if (FInput::IsKeyPressed(EKeyCode::Num2))
	{
		ChangeState(EGameState::Playing);
	}
	else if (FInput::IsKeyPressed(EKeyCode::Num3))
	{
		ChangeState(EGameState::GameOver);
	}
	else if (FInput::IsKeyPressed(EKeyCode::Num4))
	{
		ChangeState(EGameState::Credit);
	}

	//현재 스테이트를 업데이트한다.
	CurrentState->Update(t);

	UParticleSystem::Update(t);
	UAudioSystem::Update();

}

void GameManager::Render(URenderer& renderer)
{
	if (!CurrentState) return;

	renderer.Prepare();

	renderer.PrepareBGShader();

	renderer.RenderBG(renderer.VertexBufferBG, renderer.NumVerticesQuad, GetTexture("BG"));

	renderer.PrepareShader();

	UParticleSystem::Render(renderer);

	CurrentState->Render(renderer);
}

void GameManager::ChangeState(EGameState NewState)
{
	//기존 스테이트에 Exit 호출로 불필요한 객체들은 제거한다.
	//새로운 스테이트를 할당하고 Init으로 초기화한다.
	
	//if (CurrentState && CurrentState->GetStateType() != NewState)
	{
		printf("Current State is %s, New State is %s\n", ToString(CurrentState->GetStateType()), ToString(NewState));
		//존재한다면 Exit 호출
		CurrentState->Exit();
		UAudioSystem::StopBGM();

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
		CurrentState->Init(*ObjRenderer);
		std::cout << "state 전환 완료" << std::endl;
	}

	
}

void GameManager::MakeGameOver(int InWinnerID)
{
	//누가 이겼는지 표시 필요함.
	WinnerID = InWinnerID;

	UAudioSystem::PlaySFX("EndGame");

	ChangeState(EGameState::GameOver);
}
