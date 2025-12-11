#pragma once
#include <string>
#include "DogeDefines.h"
#include "Component.h"
#include "Vector3.h"
#include "Color.h"

// 빛 관리 방식
// 1. Light 컴뽀넌트를 추가한다
// 2. Scene에서 오브젝트 순회할 때 Light 컴포넌트가 달려있나 체크한다 (아니면 이 부분은 렌더러같은 컴포넌트 추가/삭제할 때 씬에 별도 배열 두고 관리하도록 바꿀 때 Light도 추가/삭제하면서 배열 갱신하는 방식으로 바꾸던가. / 혹은 오브젝트는 어차피 업데이트 때문에 순회해야 하니 그 때마다 O(1)로 렌더러, 라이트 목록을 갱신해두는 방법도 나쁘지 않아보임)
// 3. 그리기 전에 현재 프레임의 Light목록을 갖고 Light 버퍼를 갱신한다.
	// ㄴ 이 때 Light 버퍼는 광원을 넉넉하게 담을 수 있는 충분한 크기로 선언해놓고, 마지막 Light에 표지를 둬서 빈 부분은 돌지 않도록 하면 됨


DOGE_NAMESPACE_BEGIN

enum class LightType { Directional };

class Light : public Component
{
public:
	LightType lightType{ LightType::Directional };

	Color diffuseColor{ 1.0f, 1.0f, 1.0f, 1.0f };
	float diffuseIntensity{ 1.0f };
	Vector3 direction{ 0.0f, -1.0f, 0.0f };

	Color specularColor{ 1.0f, 1.0f, 1.0f, 1.0f };
	float specularIntensity{ 1.0f };
};

DOGE_NAMESPACE_END

using Light = DogeEngine::Light;