#pragma once
#include "IGameState.h"
#include "RectRender.h"
#include "RectBuffer.h"
#include "Bar.h"

class WidgetBase;
class URenderer;
class TextBlock;

class MainMenuState :
    public IGameState
{
public:
	MainMenuState();
	virtual ~MainMenuState();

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

	EGameState GetStateType() const override { return EGameState::MainMenu; }

private:
	//HUD 위젯
	WidgetBase* Widget;

	//동적 위젯
	TextBlock* SelectCursor;
	RectRender RectRenderer;

	RectBuffer BlackRect1 ;
	RectBuffer BlackRect2;
	RectBuffer WhiteRect1 ;
	RectBuffer WhiteRect2;

	// 흰색 상자 깜빡임
	float WhiteBlinkTimer = 0.0f;
	float WhiteBlinkInterval = 1.0f;
	bool IsWhiteRectVisible = true;

	UBar* bar;
	int currentIx = 0;

	float delayCur = 0.0f;

	float delay = 0.2f;

	std::vector<FVector> menuLocation;
};

