#include "Animator3D.h"
#include "MeshRenderer.h"
#include "Mesh.h"
#include "Bone.h"

#include "Vector3.h"

#include "TimeManager.h"
#include "Object.h"
#include "Math.h"

DOGE_NAMESPACE_BEGIN

void Animator3D::ResetBoneTrnasformVector()
{
	boneTransforms.clear();
}

void Animator3D::UpdateBoneTransformVector(MeshRenderer* mRenderer)
{
	boneTransforms.clear();

	Mesh* mesh = mRenderer->mesh;
	auto& boneVector = mesh->GetBoneVector();

	boneTransforms.resize(boneVector.size());
	for (int i = 0; i < boneTransforms.size(); ++i)
	{
		boneTransforms[i].localTransformMatrix = boneVector[i]->initialLocalTransformMatrix;
		boneTransforms[i].globalTransformMatrix = boneVector[i]->initialLocalTransformMatrix;
	}
}

void Animator3D::UpdateLocalBoneTransform(MeshRenderer* mRenderer)
{
	/*MeshRenderer* mRenderer = GetOwner()->GetComponent<MeshRenderer>();
	if (mRenderer == nullptr || mRenderer->enable == false || mRenderer->mesh == nullptr) return;*/

	auto& boneMap = mRenderer->mesh->GetBoneMap();

	for (int i = 0; i < currentAnimation->GetBoneAnimationNum(); ++i)
	{
		Animation3D::Node* boneAnim = currentAnimation->GetBoneAnimation(i);

		if (boneMap.find(boneAnim->name) == boneMap.end()) continue;

		Bone* bone = boneMap[boneAnim->name];
		unsigned int boneIdx = bone->boneIndex;

		// test
		if (smoothConversionLeftTime > 0.0f)
		{
			boneTransforms[boneIdx].localTransformMatrix = SmoothInterpolateBoneTransform(bone, boneAnim);
		}
		else
		{
			boneTransforms[boneIdx].localTransformMatrix = InterpolateBoneTransform(boneAnim);
		}
	}
	smoothConversionLeftTime -= Time::GetDeltaTime();
	smoothConversionLerp_t += Time::GetDeltaTime() / smoothConversionDuration;
	if (smoothConversionLerp_t >= 1.0f) smoothConversionLerp_t = 1.0f;
}

void Animator3D::UpdateGlobalBoneTransform(MeshRenderer* mRenderer)
{
	/*MeshRenderer* mRenderer = GetOwner()->GetComponent<MeshRenderer>();
	if (mRenderer == nullptr || mRenderer->enable == false || mRenderer->mesh == nullptr) return;*/

	auto& boneMap = mRenderer->mesh->GetBoneMap();

	for (int i = 0; i < currentAnimation->GetBoneAnimationNum(); ++i)
	{
		Animation3D::Node* boneAnim = currentAnimation->GetBoneAnimation(i);

		if (boneMap.find(boneAnim->name) == boneMap.end()) continue;
		if (visited.find(boneAnim->name) != visited.end()) continue; // 자식에게 방문했다는 건, 그 놈의 모든 조상에게도 방문했다는 뜻.
		// 반대로 자식에게 방문하지 않았다는 건, 그 놈의 모든 조상도 방문하지 않았다는 뜻.

		Bone* bone = boneMap[boneAnim->name];
		while (bone->parent != nullptr)
		{
			bone = bone->parent;
		}

		boneTransforms[bone->boneIndex].globalTransformMatrix = boneTransforms[bone->boneIndex].localTransformMatrix;
		UpdateGlobalBoneTransformRecursively(bone);
	}
}

void Animator3D::UpdateGlobalBoneTransformRecursively(Bone* bone)
{
	visited.insert(bone->name);
	for (int i = 0; i < bone->childs.size(); ++i)
	{
		unsigned int parentIdx = bone->boneIndex;
		unsigned int childIdx = bone->childs[i]->boneIndex;

		boneTransforms[childIdx].globalTransformMatrix = boneTransforms[childIdx].localTransformMatrix * boneTransforms[parentIdx].globalTransformMatrix;
		UpdateGlobalBoneTransformRecursively(bone->childs[i]);
	}
}

Matrix Animator3D::InterpolateBoneTransform(Animation3D::Node* boneAnim)
{
	std::pair<unsigned int, unsigned int> sectionIdx = boneAnim->GetAppropriateKeyIndex(currentTimePoint);
	Animation3D::KeyFrame* lKeyFrame = &boneAnim->keyFrames[sectionIdx.first];
	Animation3D::KeyFrame* rKeyFrame = &boneAnim->keyFrames[sectionIdx.second];

	float t{ 0.0f }; // 보간 인자
	if (sectionIdx.first == sectionIdx.second)
	{
		t = 0.0f;
	}
	else
	{
		t = (currentTimePoint - lKeyFrame->time) / (rKeyFrame->time - lKeyFrame->time);
	}

	Vector3 interpolatedPosition = Vector3::Lerp(lKeyFrame->position, rKeyFrame->position, t);
	Vector3 interpolatedScale = Vector3::Lerp(lKeyFrame->scale, rKeyFrame->scale, t);
	// 회전은 Lerp가 아니라 Slerp 써야 됨
	XMVECTOR lQuat = XMLoadFloat4(&lKeyFrame->rotation);
	XMVECTOR rQuat = XMLoadFloat4(&rKeyFrame->rotation);
	XMVECTOR slerpedQuat = XMQuaternionSlerp(lQuat, rQuat, t);

	Matrix posMat = Matrix::CreateTranslation(interpolatedPosition.x, interpolatedPosition.y, interpolatedPosition.z);
	if (enableFixRoot && boneAnim->name == rootBoneName) posMat = Matrix();
	Matrix rotMat = Matrix::CreateFromQuaternion(slerpedQuat);
	Matrix scaleMat = Matrix::CreateScale(interpolatedScale.x, interpolatedScale.y, interpolatedScale.z);

	return scaleMat * rotMat * posMat;
}

Matrix Animator3D::SmoothInterpolateBoneTransform(Bone* bone, Animation3D::Node* boneAnim)
{
	std::pair<unsigned int, unsigned int> sectionIdx = boneAnim->GetAppropriateKeyIndex(currentTimePoint);
	Animation3D::KeyFrame* lKeyFrame = &boneAnim->keyFrames[sectionIdx.first];
	Animation3D::KeyFrame* rKeyFrame = &boneAnim->keyFrames[sectionIdx.second];

	float t{ 0.0f }; // 보간 인자
	if (sectionIdx.first == sectionIdx.second)
	{
		t = 0.0f;
	}
	else
	{
		t = (currentTimePoint - lKeyFrame->time) / (rKeyFrame->time - lKeyFrame->time);
	}

	Vector3 interpolatedPosition = Vector3::Lerp(lKeyFrame->position, rKeyFrame->position, t);
	Vector3 interpolatedScale = Vector3::Lerp(lKeyFrame->scale, rKeyFrame->scale, t);
	// 회전은 Lerp가 아니라 Slerp 써야 됨
	XMVECTOR lQuat = XMLoadFloat4(&lKeyFrame->rotation);
	XMVECTOR rQuat = XMLoadFloat4(&rKeyFrame->rotation);
	XMVECTOR slerpedQuat = XMQuaternionSlerp(lQuat, rQuat, t);

	unsigned int boneIdx = bone->boneIndex;
	Vector3 finalPos = Vector3::Lerp(boneTransforms[boneIdx].prePosition, interpolatedPosition, smoothConversionLerp_t);
	Vector3 finalScale = Vector3::Lerp(boneTransforms[boneIdx].preScale, interpolatedScale, smoothConversionLerp_t);
	XMVECTOR _finalRot = XMLoadFloat4(&boneTransforms[boneIdx].preRotation);
	XMVECTOR finalRot = XMQuaternionSlerp(_finalRot, slerpedQuat, smoothConversionLerp_t);

	Matrix posMat = Matrix::CreateTranslation(finalPos.x, finalPos.y, finalPos.z);
	if (enableFixRoot && boneAnim->name == rootBoneName) posMat = Matrix();
	Matrix rotMat = Matrix::CreateFromQuaternion(finalRot);
	Matrix scaleMat = Matrix::CreateScale(finalScale.x, finalScale.y, finalScale.z);

	return scaleMat * rotMat * posMat;
}

void Animator3D::SetAnimation(Animation3D* animation)
{
	if (enableAnimationBlending && currentAnimation != nullptr)
	{
		smoothConversionLeftTime = 1.0f;
		smoothConversionLerp_t = 0.0f;
		

		MeshRenderer* mRenderer = GetOwner()->GetComponent<MeshRenderer>();
		if (mRenderer == nullptr || mRenderer->enable == false || mRenderer->mesh == nullptr) return;

		auto& boneMap = mRenderer->mesh->GetBoneMap();

		// 이 부분 뭥미
		for (int i = 0; i < currentAnimation->GetBoneAnimationNum(); ++i)
		{
			Animation3D::Node* boneAnim = currentAnimation->GetBoneAnimation(i);

			if (boneMap.find(boneAnim->name) == boneMap.end()) continue;

			Bone* bone = boneMap[boneAnim->name];
			unsigned int boneIdx = bone->boneIndex;
			boneTransforms[boneIdx].preLocalTransformMatrix = boneTransforms[boneIdx].localTransformMatrix;
		
			std::pair<unsigned int, unsigned int> sectionIdx = boneAnim->GetAppropriateKeyIndex(currentTimePoint);
			Animation3D::KeyFrame* lKeyFrame = &boneAnim->keyFrames[sectionIdx.first];
			Animation3D::KeyFrame* rKeyFrame = &boneAnim->keyFrames[sectionIdx.second];

			float t{ 0.0f }; // 보간 인자
			if (sectionIdx.first == sectionIdx.second)
			{
				t = 0.0f;
			}
			else
			{
				t = (currentTimePoint - lKeyFrame->time) / (rKeyFrame->time - lKeyFrame->time);
			}


			boneTransforms[boneIdx].prePosition = Vector3::Lerp(lKeyFrame->position, rKeyFrame->position, t);
			boneTransforms[boneIdx].preScale = Vector3::Lerp(lKeyFrame->scale, rKeyFrame->scale, t);
			XMVECTOR lQuat = XMLoadFloat4(&lKeyFrame->rotation);
			XMVECTOR rQuat = XMLoadFloat4(&rKeyFrame->rotation);
			XMVECTOR slerpedQuat = XMQuaternionSlerp(lQuat, rQuat, t);
			boneTransforms[boneIdx].preRotation = Quaternion{ slerpedQuat.m128_f32[0], slerpedQuat.m128_f32[1], slerpedQuat.m128_f32[2], slerpedQuat.m128_f32[3] };
		}



		if (boneTransforms.size() != mRenderer->mesh->GetBoneVector().size()) UpdateBoneTransformVector(mRenderer);
	}

	currentAnimation = animation;
	Reset();
	Play();
}

Animation3D* Animator3D::GetCurrentAnimation()
{
	return currentAnimation;
}

void Animator3D::Update()
{
	if (currentAnimation == nullptr || isRunning == false) return;

	currentTimePoint += currentAnimation->GetTicksPerSecond() * Time::GetDeltaTime() * speedMult;

	if (currentTimePoint > currentAnimation->GetDuration())
	{
		if (isLoop == true)
		{
			currentTimePoint = fmod(currentTimePoint, currentAnimation->GetDuration());
		}
		else if (isLoop == false)
		{
			currentTimePoint = currentAnimation->GetDuration();
			isRunning = false;
		}
	}


	MeshRenderer* mRenderer = GetOwner()->GetComponent<MeshRenderer>();
	if (mRenderer == nullptr || mRenderer->enable == false || mRenderer->mesh == nullptr) return;

	if (mRenderer->mesh->GetBoneVector().size() != boneTransforms.size()) UpdateBoneTransformVector(mRenderer);
	UpdateLocalBoneTransform(mRenderer); // 로컬 변환 행렬 갱신
	visited.clear();
	UpdateGlobalBoneTransform(mRenderer); // 글로벌 변환 행렬 갱신
}

bool Animator3D::IsAnimationDone()
{
	if (currentAnimation == nullptr) return false;
	if (isLoop == true) return false;

	if (currentAnimation->GetDuration() <= currentTimePoint) return true;
	else return false;
}

void Animator3D::Play()
{
	isRunning = true;
}

void Animator3D::Pause()
{
	isRunning = false;
}

void Animator3D::Reset()
{
	currentTimePoint = 0.0f;

	MeshRenderer* mRenderer = GetOwner()->GetComponent<MeshRenderer>();
	if (mRenderer == nullptr || mRenderer->enable == false || mRenderer->mesh == nullptr)
	{
		ResetBoneTrnasformVector();
	}
	else
	{
		if (boneTransforms.size() != mRenderer->mesh->GetBoneVector().size()) UpdateBoneTransformVector(mRenderer);
		UpdateLocalBoneTransform(mRenderer);
	}
}


DOGE_NAMESPACE_END