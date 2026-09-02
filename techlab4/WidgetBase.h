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
};

class WidgetBase
{
public:


	void Init(const std::vector<TextBlockData>& pTextBlockDatas);
	void Update(float dt);
	void Render(FTextRenderer* textrenderer);
	//선택한 인덱스 조회
	int GetSelectedID()const;


private:
	std::vector<TextBlock*> Blocks;
	TextBlock* SelectedBlock;
	int SelectedIndex;

	//작성할 블록 데이터
	std::vector<TextBlockData> TextBlockDatas;
};

