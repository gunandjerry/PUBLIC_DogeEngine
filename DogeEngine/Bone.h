#pragma once
#include <string>
#include <vector>
#include "DirectXFramework.h"
#include "AssimpFramework.h"
#include "DogeDefines.h"
#include "Matrix.h"

DOGE_NAMESPACE_BEGIN

struct Bone
{
	friend class Animator3D;

	std::string name;

	Bone* parent{ nullptr };
	std::vector<Bone*> childs;

	unsigned int boneIndex{ 0 };

	// bind pose(애니메이션이 입혀지기 전 기본 자세, 인간형 캐릭터들은 흔히 T-Pose인 기본 상태)에서의 본의 global bind pose(루트 노드로부터 재귀적으로 local bind pose가 곱해져 구해진 것, 해당 본의 오브젝트 공간에서의 좌표값) 행렬의 역행렬
	// 바인드 포즈는 본이 배치된 '기본자세'를 뜻하므로 상수값이다. 역행렬인 이유는 정점의 로컬 공간상 좌표에 이걸 곱하면 해당 본 공간의 상대 좌표로 변환이 가능하며, 우린 그걸 쓸 것이기 때문이다. 정점도 결국 bind pose상에서의 위치 좌표만을 가지고 있음을 명심하자.
	// 앞서 말한 대로 localBindPos * parentGlobalBindPos를 곱한 뒤 역행렬을 취하면 구할 수 있다. 근데 Assimp가 mOffsetMatrix에 넣어서 가져다 준다.
	Matrix inverseGlobalBindTransform{ };
	Matrix initialLocalTransformMatrix{ }; // 바인드 포즈 상태일 때의 본의 변환 행렬

	// aiMatrix는 열 우선이라 DirectX에서 사용하려면 행우선이 되게 전치해야 한다.
	void SetOffsetMatrixFromAiMatrix(aiMatrix4x4 aiMat);
	void SetInitialLocalTransformMatrixFromAiMatrix(aiMatrix4x4 aiMat);
};

DOGE_NAMESPACE_END