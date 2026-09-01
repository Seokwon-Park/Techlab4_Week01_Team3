#pragma once

#include "UPrimitive.h"
#include "KeyCode.h"

class APlayer
{
public:
	APlayer() = default;
	~APlayer() =default;

	inline void Setup(UPrimitive* InPrimitive, EKeyCode InKey1, EKeyCode InKey2, int InSpeed, int InPlayerID)
	{
		Primitive = InPrimitive;
		Key1 = InKey1;
		Key2 = InKey2;
		Speed = InSpeed;
		PlayerID = InPlayerID;
	}
	inline void SetPrimitive(UPrimitive* InPrimitive) { Primitive = InPrimitive; };
	inline void SetKey1(EKeyCode InKey) { Key1 = InKey; };
	inline void SetKey2(EKeyCode InKey) { Key2 = InKey; };
	inline void SetSpeed(int InSpeed) { Speed = InSpeed; };
	inline void SetPlayerID(int InPlayerID) { PlayerID = InPlayerID; };
	void Update(float dt);

private:
	UPrimitive* Primitive;
	EKeyCode Key1 = EKeyCode::A;
	EKeyCode Key2 = EKeyCode::D;
	int Speed = 1;
	int PlayerID = 0;
};