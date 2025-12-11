#pragma once
#include "DirectXFramework.h"
#include "Vector3.h"
#include "Color.h"
#include "GizmoVertex.h"
#include "GizmoMesh.h"
#include "Quaternion.h"
#include "DogeDefines.h"
#include "Matrix.h"
#include "Color.h"

// Todo
// 1. 유니티처럼 DrawScene 마지막에 Draw 호출 전에 Batch Begin하고 Draw 호출하고 Batch End() 할까? ~ PrimitiveBatch가 Begin ~ End 사이의 그리기 명령을 일괄로 처리하기 때문에 이래야 효율이 좋다. 다만 그럼 Update류에선 드로우가 불가능하지만, 사실 Draw에서만 그리기 명령을 수행하는 게 맞는 거 같기도 하고.


DOGE_NAMESPACE_BEGIN

class Gizmo
{
	// DXTK Primitive Batch
public:
	static void XM_CALLCONV DrawBounds(const DirectX::BoundingBox& box, Color color = { 1, 0, 0, 1 });
	static void XM_CALLCONV DrawBounds(const DirectX::BoundingOrientedBox& bob, Color color = { 1, 0, 0, 1 });
	static void XM_CALLCONV DrawBounds(const DirectX::BoundingSphere& sphere, Color color = { 1, 0, 0, 1 });
private:
	static void XM_CALLCONV DrawCube(PrimitiveBatch<VertexPositionColor>* batch, CXMMATRIX matWorld, Color color);
	static void XM_CALLCONV DrawRing(PrimitiveBatch<VertexPositionColor>* batch, FXMVECTOR origin, FXMVECTOR majorAxis, FXMVECTOR minorAxis, Color color);


public:





	// 공사중
	static void DrawLines(GizmoMesh& lines, Color& color, Quaternion rotation = { 0 ,0, 0, 1 });
public:
	static void DrawLine(Vector3 start, Vector3 end, Color color = { 1, 0, 0, 1 });
	// 기본적으로 축에 정렬된 박스
	
	
	// 제대로 동작하지 않음. 내 이해의 범주를 벗어남. 봉인하자.
	//static void DrawBox(Vector3 center, float width, float depth, float height, Color color = { 1, 0, 0, 1 }, Quaternion rotation = { 0 ,0, 0, 1 });
	//static void DrawBox(Vector3 min, Vector3 max, Color color = { 1, 0, 0, 1 }, Quaternion rotation = { 0 ,0, 0, 1 });
	static void DrawBoundingBoxRotated(Vector3 center, float width, float depth, float height, Matrix object_world_matrix, Color color = { 1, 0, 0, 1 });
	static void DrawBoundingBox(Vector3 position, Vector3 scale, Quaternion rotation, Vector3 center, float width, float depth, float height, Color color = { 1, 0, 0, 1 });

	static void DrawCapsule(Vector3 center, float box_height, float box_width);




private:
};

DOGE_NAMESPACE_END

using Gizmo = DogeEngine::Gizmo;