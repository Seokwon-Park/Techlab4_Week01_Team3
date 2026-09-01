#include "EGameState.h"
#include <cassert>

const char* ToString(EGameState state)
{
	switch (state)
	{
		case EGameState::MainMenu:
			return "MainMenu";
			break;
		case EGameState::Playing:
			return "Playing";
			break;
		case EGameState::GameOver:
			return "GameOver";
			break;
		case EGameState::Credit:
			return "Credit";
			break;
	}

	assert(false && "ToString(EGameState) : 처리되지 않은 enum 값");
	return "Unknown";
}
