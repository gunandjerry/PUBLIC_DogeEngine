#pragma once
#include <string>
#include <vector>
#include "DirectXFramework.h"
#include "Vector3.h"
#include "Quaternion.h"
#include "DogeDefines.h"
#include "Matrix.h"

DOGE_NAMESPACE_BEGIN

class Animation3D
{
	friend class ResourceManager;
public:
	struct KeyFrame
	{
		float time; // duration 아님, 이 키 프레임이 있는 위치
		Vector3 position;
		Quaternion rotation;
		Vector3 scale;
	};
	// Bone만 있는 게 아니라 오브젝트 자체의 트랜스폼도 조절할 수 있도록 BoneAnimation 대신 Node라는 용어 사용
	struct Node
	{
		std::string name;
		std::vector<Animation3D::KeyFrame> keyFrames;

		// 현재 애니메이션 진행 시간이 전달되면 해당 시점을 포함하는 구간을 이루는 KeyFrame 인덱스를 반환
		std::pair<unsigned int, unsigned int> GetAppropriateKeyIndex(float timePoint);
	};
private:
	std::string name;
	float duration; // 전체 틱 수
	float ticksPerSecond; // 초당 틱 수
	std::vector<Node*> nodes;
public:
	float GetDuration();
	// GetDuration()과 동일함.
	float GetTotalTicksNum();
	
	float GetTicksPerSecond();

	int GetBoneAnimationNum();

	Node* GetBoneAnimation(int idx);


	std::string GetName();

	~Animation3D()
	{
		for (auto b : nodes)
		{
			delete b;
		}
	}
};

DOGE_NAMESPACE_END

using Animation3D = DogeEngine::Animation3D;