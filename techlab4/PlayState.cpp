#include "PlayState.h"
#include "GameManager.h"
#include "EGameState.h"
#include "WidgetBase.h"
#include "FontManager.h"
#include"Input.h"

#include <iostream>
#include "AudioSystem.h"

PlayState::PlayState()
{
	Widget = nullptr;
}

PlayState::~PlayState()
{
}

void PlayState::Init(URenderer& renderer)
{
	std::cout << "this is PlayState" << std::endl;

	Widget = new WidgetBase();

	std::vector<TextBlockData> PlayStateData = {
		{L"HP", -790, 436},
		{L"Player1", -790, 406},
		{L"HP", 750, 436},
		{L"Player2", 690, 406},
	};

	Widget->Init(PlayStateData);

	UAudioSystem::PlayBGM(GameManager::GetAudioClip("BGM"));
	UAudioSystem::SetBGMVolume(0.1f);

	std::vector<std::string> BrickColors =
	{
		"Orange",
		"Yellow",
		"Brown",
		"Lime",
		"Cyan",
		"Red",
	};

	Colors.resize(BrickColors.size());
	for (int i = 0; i < BrickColors.size(); i++)
	{
		Colors[i] = GameManager::GetTexture(BrickColors[i].c_str());
	}


	CrackedColors.resize(BrickColors.size());
	for (int i = 0; i < BrickColors.size(); i++)
	{
		CrackedColors[i] = GameManager::GetTexture(("Cracked" + BrickColors[i]).c_str());
	}

	Manager.Init(1000);

	bool blsExit = false;
	bool bEnableGravity = false;


	int randomMapidx = URandom::GetInt(1, 11);
	std::string mapName = "map" + std::to_string(randomMapidx) + ".txt";
	brickMap.LoadMap(mapName);
	//brickMap.LoadMap("map6.txt");

	Players.resize(2);
	Players[0] = new APlayer();
	Players[1] = new APlayer();
	PlayerSettings Setting;
	Setting.UpKey = EKeyCode::W;
	Setting.DownKey = EKeyCode::S;
	Setting.LaunchKey = EKeyCode::V;
	Setting.Speed = Config::Bar::barSpeed;
	Setting.StartLoc = FVector(-700.0f, 0.0f, 0.0f);
	Setting.PlayerID = 1;
	Setting.HP = Config::Player::playerLife;
	Players[0]->Init(Setting);

	Setting.UpKey = EKeyCode::Up;
	Setting.DownKey = EKeyCode::Down;
	Setting.LaunchKey = EKeyCode::Slash;
	Setting.Speed = Config::Bar::barSpeed;
	Setting.StartLoc = FVector(700.0f, 0.0f, 0.0f);
	Setting.PlayerID = -1;
	Setting.HP = Config::Player::playerLife;
	Players[1]->Init(Setting);

	Balls.resize(2);
	Balls[0] = new UBall({ -600.0f, 0.0f, 0.0f }, { -3.0f, 0.0f, 0.0f });
	Balls[1] = new UBall({ 600.0f, 0.0f, 0.0f }, { 3.0f, 0.0f, 0.0f });

	Players[0]->ResetBall(Balls[0]);
	Players[1]->ResetBall(Balls[1]);

	for (UBall* Ball : Balls)
	{
		Manager.Add(Ball);
	}

	Life.resize(Players.size());
	for (int i = 0; i < Players.size(); i++)
	{
		Manager.Add(Players[i]->GetPrimitive());
		Life[i].resize(Players[i]->GetHP());
		for (int j = 0; j < Life[i].size(); j++)
		{
			Life[i][j] = new ULife();
			if (Players[i]->GetPlayerID() == -1)
			{
				Life[i][j]->Color = FVector(1.0f, 0.15f, 0.25f); 
			}
			else
			{
				Life[i][j]->Color = FVector(0.1f, 0.55f, 1.0f);
			}

			Life[i][j]->Location = FVector(730.0f, 0.0f, 0.0f) * -Players[i]->GetPlayerID() +
				FVector(Config::Ball::ballRadius * 2 * j * Players[i]->GetPlayerID(), 420.0f, 0.0f);
			Life[i][j]->Scale = FVector(Config::Ball::ballRadius, Config::Ball::ballRadius, Config::Ball::ballRadius);
			Manager.Add(Life[i][j]);
		}
	}

	Bricks.resize(20);
	//TODO:: 맵 추가후 벽돌맵 하드코딩 수정
	//for (int i = 0; i < 4; ++i)
	//{
	//	for (int j = 0; j < 5; j++)
	//	{
	//		float x = -200.0f + j * 100.0f;
	//		float y = -300.0f + i * 150.0f;
	//		Bricks[i * 5 + j] = new UBrick({ x, y, 0.0f }, 50.0f, 100.0f, 3);
	//		Manager.Add(Bricks[i * 5 + j]);
	//	}
	//}
	for (int brickMapRow = 0; brickMapRow < brickMap.height; ++brickMapRow)
	{
		for (int brickMapCol = 0; brickMapCol < brickMap.width; ++brickMapCol)
		{
			UBrick* brick = brickMap.GetBrick(brickMapRow, brickMapCol);
			if (brick)
			{
				brick->SetTexture(Colors[brick->Type % Colors.size()]);
				brick->SetCracked(CrackedColors[brick->Type % CrackedColors.size()]);
				Manager.Add(brick);
			}
		}
	}
}

void PlayState::Update(float t)
{
	const int SubSteps = 4;
	const float SubDeltaTime = t / static_cast<float>(SubSteps);

	for (int Step = 0; Step < SubSteps; ++Step)
	{
		// 1. 이동 (서브스텝 단위로 조금씩)
		for (int i = 0; i < Manager.Size; ++i)
		{
			Manager.Data[i]->UpdatePrimitive(SubDeltaTime);
		}

		// 2. 충돌 (매 서브스텝마다)
		for (int i = 0; i < Manager.Size; ++i)
		{
			for (int j = i + 1; j < Manager.Size; ++j)
			{
				Manager.Data[i]->HandleCollision(Manager.Data[j]);
			}
		}
	}

	for (APlayer* player : Players)
	{
		if (player->GetHP() <= 0)
		{
			GameManager::GetInstance().MakeGameOver(player->GetPlayerID() * -1);
			UAudioSystem::PlaySFX("PlayerDamage");
			return;
		}
		player->Update(t);

	}

	for (int i = 0; i < brickMap.height; i++)
	{
		for (int j = 0; j < brickMap.width; j++)
		{
			UBrick* brick = brickMap.GetBrick(i, j);
			if (brick && brick->BrickLife <= 0)
			{
				brick->LastHitPlayer->OnDestroyBrick(true);
				if (brick->LastHitPlayer->GetPlayerID() == 1)
				{
					Players[1]->OnDestroyBrick(false);
				}
				else
				{
					Players[0]->OnDestroyBrick(false);
				}
				Manager.RemovePrimitive(brick->GetHandle());
				if (brick->Type == 5)
				{
					KingDead(brick);
					return;
				}
				else
					brickMap.EraseBrick(i, j);
				UAudioSystem::PlaySFX("Break");
			}
		}
	}

	//for (int i = 0; i < Bricks.size(); ++i)
	//{
	//	if (Bricks[i] && Bricks[i]->BrickLife <= 0)
	//	{
	//		delete Bricks[i];
	//		Bricks[i] = nullptr;
	//		i--;
	//	}
	//}

	for (int i = 0; i < Balls.size(); ++i)
	{
		UBall* Ball = Balls[i];
		if (Ball->Location.x - Ball->Radius < -800.0f)
		{
			Players[0]->DoDamage(1);
			Manager.RemovePrimitive(Life[0].back()->GetHandle());
			delete Life[0].back();
			Life[0].pop_back();
			Players[0]->ResetBall(Ball);
			UAudioSystem::PlaySFX("BallDead");
		}
		else if (Ball->Location.x + Ball->Radius > 800.0f)
		{
			Players[1]->DoDamage(1);
			Manager.RemovePrimitive(Life[1].back()->GetHandle());
			delete Life[1].back();
			Life[1].pop_back();
			Players[1]->ResetBall(Ball);
			UAudioSystem::PlaySFX("BallDead");
		}
	}
}

//void PlayState::Render(URenderer& renderer)
//{
//
//	for (APlayer* player : Players)
//	{
//		player->Render(renderer);
//	}
//	UParticleSystem::Render(renderer);
//	for (int i = 0; i < Manager.Size; ++i)
//	{
//		Manager.Data[i]->RenderPrimitive(renderer);
//	}
//}

void PlayState::Render(URenderer& renderer)
{
	for (APlayer* player : Players)
	{
		player->Render(renderer);
	}
	UParticleSystem::Render(renderer);
	for (int i = 0; i < Manager.Size; ++i)
	{
		Manager.Data[i]->RenderPrimitive(renderer);
	}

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

	Manager.Release();
	for (int i = 0; i < Players.size(); i++)
	{
		delete Players[i];
		Players[i] = nullptr;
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

void PlayState::KingDead(UBrick* brick)
{
	//TODO:: king brick 파괴 또는 메시지 띄우기 후에 입력 받아서 state 변환
	std::cout << "King is Dead" << std::endl;
	std::cout << "king slayer ID " << brick->LastHitPlayer->GetPlayerID() << std::endl;
	//TODO:: GAMEOVER 띄워주기
	UAudioSystem::PlaySFX("KingDead");
	GameOver(brick->LastHitPlayer);
}

void PlayState::GameOver(APlayer* player)
{
	for (UBall* ball : Balls)
	{
		ball->Velocity = 0.0f;
	}
	for (APlayer* player : Players)
	{
		player->SetBarSpeed(0.0f);
	}
	for (int i = 0; i < brickMap.height; i++)
	{
		for (int j = 0; j < brickMap.width; j++)
		{
			if (UBrick* brick = brickMap.GetBrick(i, j))
			{
				Manager.RemovePrimitive(brick->GetHandle());
				brickMap.EraseBrick(i, j);
			}
		}
	}
	GameManager::GetInstance().MakeGameOver(player->GetPlayerID());
}