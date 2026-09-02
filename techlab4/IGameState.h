#pragma once
#include "EGameState.h"
#include "AudioSystem.h"
class URenderer;

class IGameState
{
public:
	virtual ~IGameState() {};
	//시작 초기화
	virtual void Init(URenderer& renderer) = 0;
	//이동, 충돌 등 업데이트
	virtual void Update(float t) = 0;
	//버퍼 업데이트, 드로우 콜 등 렌더
	virtual void Render(URenderer& renderer) = 0;
	//제거 및 초기화
	virtual void Exit() = 0;
	//Update, Render 조기 종료 설정
	virtual void Pause(bool pPause) = 0;
	//내 타입
	virtual EGameState GetStateType() const = 0;
};

