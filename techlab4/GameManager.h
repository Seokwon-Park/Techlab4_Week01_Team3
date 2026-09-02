#pragma once
#include "EGameState.h"

#include "Texture2D.h"
#include "AudioClip.h"
#include <unordered_map>
#include <string>

class IGameState;
class URenderer;

class GameManager
{
public:
	//싱글톤 생성
	static GameManager& GetInstance()
	{
		static GameManager instance;
		return instance;
	}

	//복사 생성자 막기
	GameManager(const GameManager&) = delete;
	GameManager& operator=(const GameManager&) = delete;

	void Init(bool* bExit);

	//t : DeltaSecond를 입력합니다.
	void Update(float t);
	void Render(URenderer& renderer);

	//State 바꾸기
	void ChangeState(EGameState NewState);

	//게임 오버로 만들기
	void MakeGameOver(int InWinnerID);

	//필요한 함수 구현해도 됩니다.

	//main에서 만든 렌더러를 받기 위함
	void SetObjRenderer(URenderer* renderer);

	void LoadTexture(const char* Name, const char* FileName);

	inline static FTexture2D* GetTexture(const char* Name) 
	{
		auto itr = GetInstance().Textures.find(Name);
		if (itr != GetInstance().Textures.end())
		{
			return itr->second;
		}
		return nullptr;
	};

	inline static FAudioClip* GetAudioClip(const char* Name)
	{
		auto itr = GetInstance().Sounds.find(Name);
		if (itr != GetInstance().Sounds.end())
		{
			return itr->second;
		}
		return nullptr;
	};
	int GetWinnerID() const { return WinnerID; }

	void Shutdown() { *bIsExit = true; }
	
private:
	//생성자를 private으로 하여 막음
	GameManager();
	//소멸자도 밖에서 소멸 못하게
	~GameManager();

private:
	//현재 스테이트
	IGameState* CurrentState = nullptr;
	//Object 렌더러
	URenderer* ObjRenderer = nullptr;

	int WinnerID = 0;

	std::unordered_map<std::string, FTexture2D*> Textures;
	std::unordered_map<std::string, FAudioClip*> Sounds;

	bool* bIsExit;
};

