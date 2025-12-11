#pragma once
#include "DogeEngine.h"

class SampleScene : public Scene
{
public:
	// 씬 초기화 (필수 오버라이드)
	void Initialize() override;

	void LoadResource();
};

