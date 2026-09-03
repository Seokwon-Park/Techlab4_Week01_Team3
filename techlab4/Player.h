#pragma once

#include <vector>
#include "Bar.h"
#include "KeyCode.h"

#include "URenderer.h"
#include "UBall.h"

struct PlayerSettings
{
	EKeyCode UpKey;
	EKeyCode DownKey;
	EKeyCode LaunchKey;
	float Speed;
	FVector StartLoc;
	int PlayerID;
	int HP;
};

class APlayer
{
public:
	APlayer();
	~APlayer();

	inline void Init(const PlayerSettings& InSettings)
	{
		UpKey = InSettings.UpKey;
		DownKey = InSettings.DownKey;
		LaunchKey = InSettings.LaunchKey;
		Speed = InSettings.Speed;
		PlayerID = InSettings.PlayerID;
		HP = InSettings.HP;
		bar->Location = InSettings.StartLoc;
	}
	inline void SetPrimitive(UBar* InBar) { bar = InBar; };
	inline void SetUpKey(EKeyCode InKey) { UpKey = InKey; };
	inline void SetDownKey(EKeyCode InKey) { DownKey = InKey; };
	inline void SetSpeed(int InSpeed) { Speed = InSpeed; };
	inline void SetPlayerID(int InPlayerID) { PlayerID = InPlayerID; };
	inline void DoDamage(int Damage) { HP -= Damage; };
	inline int GetPlayerID() const { return PlayerID; };
	inline int GetHP() const { return HP; };
	inline void SetBarSpeed(float barSpeed) { Speed = barSpeed; };

	inline UPrimitive* GetPrimitive() const { return bar; }

	inline FVector GetActorLocation() const { return bar->Location; }

	void Render(URenderer Renderer) { bar->RenderPrimitive(Renderer); }
	void Update(float dt);

	void Launch();

	void ResetBall(UBall* Ball);

	void OnDestroyBrick(bool bIsBreaker);

private:
	UBar* bar;

	std::vector<UBall*> OwnBalls;

	EKeyCode UpKey = EKeyCode::A;
	EKeyCode DownKey = EKeyCode::D;
	EKeyCode LaunchKey = EKeyCode::Space;
	float Speed = 0.1f;
	int PlayerID = 0;
	int HP = 0;

	int DestroyedCount = 0;

	float ForceLaunchTimer = 0.0f;
	float ForceLaunchLimit = 5.0f;
};