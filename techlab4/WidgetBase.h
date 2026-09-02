#pragma once
#include <vector>
#include <string>

class TextBlock;
class FTextRenderer;

struct TextBlockData
{
	std::wstring Text;
	int posX;
	int posY;
	float offsetx = 0.f;
	float offsety = 0.f;
	float scale = 1.f;
};

class WidgetBase
{
public:
	~WidgetBase();


	void Init(const std::vector<TextBlockData>& pTextBlockDatas);
	void Update(float dt);
	void Render(FTextRenderer* textrenderer);

	//선택한 인덱스 조회
	int GetSelectedID()const;

	//TextBlock 해제 및 제거
	void Release();

	//개별 TextBlock 등록
	void AddTextBlock(TextBlock* NewBlock, TextBlockData& BlockData);

	void UpdateSelectedCursor(int plusindex);

	void ClickMainMenuSpaceBar();

private:
	std::vector<TextBlock*> Blocks;
	TextBlock* SelectedBlock = nullptr;
	int SelectedIndex;

	//작성할 블록 데이터
	std::vector<TextBlockData> TextBlockDatas;
};

