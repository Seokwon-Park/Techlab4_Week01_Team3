#pragma once

//게임 진행을 위한 스테이트
enum class EGameState
{
	MainMenu,
	Playing,
	GameOver,
	Credit
};

const char* ToString(EGameState state);