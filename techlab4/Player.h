#pragma once

#include "Bar.h"
#include "KeyCode.h"

class APlayer
{
public:
	APlayer() = default;
	~APlayer() =default;

	inline void Setup(UBar* InBar, EKeyCode InKey1, EKeyCode InKey2, float InSpeed, int InPlayerID, int InHP = 0)
	{
		Bar = InBar;
		Key1 = InKey1;
		Key2 = InKey2;
		Speed = InSpeed;
		PlayerID = InPlayerID;
		HP = InHP;
	}
	inline void SetPrimitive(UBar* InBar) { Bar = InBar; };
	inline void SetKey1(EKeyCode InKey) { Key1 = InKey; };
	inline void SetKey2(EKeyCode InKey) { Key2 = InKey; };
	inline void SetSpeed(int InSpeed) { Speed = InSpeed; };
	inline void SetPlayerID(int InPlayerID) { PlayerID = InPlayerID; };
	inline int GetPlayerID() const { return PlayerID; };
	void Update(float dt);

private:
	UBar* Bar;
	EKeyCode Key1 = EKeyCode::A;
	EKeyCode Key2 = EKeyCode::D;
	float Speed = 0.1f;
	int PlayerID = 0;
	int HP = 0;
};