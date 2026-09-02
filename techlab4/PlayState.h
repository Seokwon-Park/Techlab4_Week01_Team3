#pragma once
#include "IGameState.h"

class URenderer;
class WidgetBase;

class PlayState :
    public IGameState
{
public:
	PlayState();
	virtual ~PlayState();

	//시작 초기화
	void Init()override;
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

private:
	//Update, Render 정지를 위해
	bool IsPause = false;

	//위젯
	WidgetBase* Widget;
};

