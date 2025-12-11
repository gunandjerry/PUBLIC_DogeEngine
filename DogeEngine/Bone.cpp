#include "Bone.h"

DOGE_NAMESPACE_BEGIN

void Bone::SetOffsetMatrixFromAiMatrix(aiMatrix4x4 mat)
{
	// Assimp는 열우선인데 DirectX는 행우선이라 전치함
	inverseGlobalBindTransform = reinterpret_cast<Matrix*>(&mat)->Transpose();
}
void Bone::SetInitialLocalTransformMatrixFromAiMatrix(aiMatrix4x4 aiMat)
{
	initialLocalTransformMatrix = reinterpret_cast<Matrix*>(&aiMat)->Transpose();
}


DOGE_NAMESPACE_END