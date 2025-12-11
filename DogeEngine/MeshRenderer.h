#pragma once
#include "DogeDefines.h"
#include "Renderer.h"


// Memo
// 1. RenderingManager가 모든 렌더링 작업을 처리하다보니 얘는 단순한 컨테이너가 되어버렸다. 이름을 바꿀까? 그래도 사용자 입장에선 Renderer라는 표현이 직관적이라 좋은데.


DOGE_NAMESPACE_BEGIN

class MeshRenderer : public Renderer
{
public:
	class Mesh* mesh{ nullptr };
	class Material* material{ nullptr };

	virtual void Render() override {}
};

DOGE_NAMESPACE_END

using MeshRenderer = DogeEngine::MeshRenderer;