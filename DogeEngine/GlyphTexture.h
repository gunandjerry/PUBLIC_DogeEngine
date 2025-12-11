#pragma once
#pragma once
#include <string>
#include "DogeDefines.h"
#include "DirectXFramework.h"

// Memo
// 1. 그리프 텍스쳐 방식(미리 글자를 렌더링한 텍스쳐를 생성하고, 이를 렌더타겟에 출력) 을 사용하므로, 출력할 문자열 혹은 폰트 설정을 바꿀 때마다 텍스쳐를 다시 생성한다. 따라서 자주 변하는 텍스트는 여러 개의 텍스트 렌더러를 추가해놓고 enable을 토글하는 식으로 사용하는 게 바람직하다.


DOGE_NAMESPACE_BEGIN

class GlyphTexture
{
	
};

DOGE_NAMESPACE_END