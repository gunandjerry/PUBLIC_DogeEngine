#pragma once
#include <vector>
#include <unordered_set>
#include <string>
#include "DirectXFramework.h"
#include "Component.h"
#include "DogeDefines.h"
#include "BoneTransform.h"
#include "Animation3D.h"
#include "Matrix.h"

// 임시 컴포넌트 / 추후 2D Animator랑 통합


// 1. Scene에서 매 업데이트마다 Animator3D.enable == true면 Update()를 호출한다.
// 2. Animator3D는 진행 시간을 누적하고, UpdateBoneTransform()을 호출한다.
// 3. 현재 시간 구간에 해당하는 두 키 프레임을 찾은 뒤, MeshRenderer.mesh에 있는 본들의 transformMatrix를 보간하여 갱신한다.
// 4. DX11Renderer는 Bone의 TransformMatrix를 받아 Bone

DOGE_NAMESPACE_BEGIN

class Animator3D : public Component
{
	// 본의 변환 행렬은 오브젝트마다 고유해야 하기 때문에 오브젝트마다 고유한 객체로서 부착되는 animtor에서 관리한다.
	std::vector<BoneTransform> boneTransforms; // 인덱스로 관리
	void ResetBoneTrnasformVector();
	void UpdateBoneTransformVector(class MeshRenderer* mRenderer); // 현재 오브젝트의 MeshRenderer에 부착된 Mesh의 boneVector 정보를 가지고 배열을 갱신한다.
	
	Animation3D* currentAnimation{ nullptr };
	float currentTimePoint{ 0.0f };
	bool isRunning{ false };


	void UpdateLocalBoneTransform(class MeshRenderer* mRenderer);
	void UpdateGlobalBoneTransform(class MeshRenderer* mRenderer);
	void UpdateGlobalBoneTransformRecursively(class Bone* bone);
	Matrix InterpolateBoneTransform(Animation3D::Node* boneAnim);


	// test
	// 애니메이션이 전환될 때 자연스럽게 전환되도록 함.
	Matrix SmoothInterpolateBoneTransform(class Bone* bone, Animation3D::Node* boneAnim);
	float smoothConversionLeftTime = 0.0f;
	float smoothConversionDuration{ 0.2f };
	float smoothConversionLerp_t{ 0.0f };
	bool enableAnimationBlending{ true };


	// 현재 프레임에 global transform matrix가 업데이트된 본의 이름 기록
	std::unordered_set<std::string> visited;
public:
	bool isLoop{ false };
	float speedMult{ 1.0f };


	// 루트 본을 움직이지 못 하게 고정함.
	std::string rootBoneName{ "mixamorig:Hips" };
	bool enableFixRoot{ true };

	std::vector<BoneTransform>& GetBoneTransforms() { return boneTransforms; }

	void SetAnimation(class Animation3D* animation);
	Animation3D* GetCurrentAnimation();

	void Update();
	bool IsAnimationDone();

	void Play();
	void Pause();
	void Reset();
};



// 본 localTransformMatrix 계산 방식 효율화
// 1. Animator에 string set 자료구조에 현재 프레임에 업데이트한 본 네임 기록
// 2. 본 벡터 순회하면서 자식한테 변환 행렬 재귀적으로 전달
// 3. 본 벡터 순회하다 string set에 이미 이름이 있으면 넘어감, 모든 자식에게 재귀적으로 전달하므로 누락될 가능성은 없음.


DOGE_NAMESPACE_END