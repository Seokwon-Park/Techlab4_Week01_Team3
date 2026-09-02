#pragma once
#include "IGameState.h"

class URenderer;
class WidgetBase;

class GameOverState :
    public IGameState
{
public:
	GameOverState();
	virtual ~GameOverState();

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

	EGameState GetStateType() const override { return EGameState::GameOver; }

private:
	WidgetBase* Widget;

	float SumTime = 0.f;
};

