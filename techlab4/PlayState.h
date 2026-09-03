#pragma once
#include "IGameState.h"
#include "Bar.h"
#include "UBall.h"
#include "UBrick.h"
#include "PrimitiveManager.h"
#include "Player.h"
#include "Random.h"
#include "AudioSystem.h"
#include "ParticleSystem.h"
#include "Life.h"
#include "BrickMap.h"
#include "GameManager.h"
#include "Random.h"
#include <string>

class URenderer;
class WidgetBase;

class PlayState :
    public IGameState
{
public:
	PrimitiveManager Manager;
	std::vector<UBall*> Balls;
	std::vector<UBrick*> Bricks;
	std::vector<std::vector<ULife*>> Life;
	UBar bar1, bar2;
	std::vector<APlayer*> Players;
	BrickMap brickMap;



	PlayState();
	virtual ~PlayState();

	//시작 초기화
	void Init(URenderer& renderer)override;
	//이동, 충동 등 업데이트
	void Update(float t)override;
	//버퍼 업데이트, 드로우 콜 등 렌더
	void Render(URenderer& renderer)override;
	//제거 및 초기화
	void Exit()override;
	//Update, Render 조기 종료 설정
	void Pause(bool pPause)override;

	//ChangeState 호출 예시
	void CallChangeState();

	EGameState GetStateType() const override { return EGameState::Playing; }
	void KingDead(UBrick* brick);
	void GameOver(APlayer* player);

private:
	//Update, Render 정지를 위해
	bool IsPause = false;

	//위젯
	WidgetBase* Widget;
	float playerSpeed;

	bool bIsStateChanged = false;
	EGameState NextState;

	std::vector<FTexture2D*> Colors;
	std::vector<FTexture2D*> CrackedColors;
};

