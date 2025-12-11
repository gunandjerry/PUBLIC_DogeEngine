#include "Gizmo.h"
#include "Core.h"
#include "RenderingManager.h"
#include "RenderingStateManager.h"
#include "ResourceManager.h"
#include "Math.h"
#include "Camera.h"

DOGE_NAMESPACE_BEGIN



void XM_CALLCONV Gizmo::DrawBounds(const DirectX::BoundingBox& box, Color color)
{
	RenderingManager& rm = Core::GetInstance().GetRenderingManager();
	PrimitiveBatch<VertexPositionColor>* batch = rm.GetPrimitiveBatch();

	rm.ReadyForDrawGizmo();
	batch->Begin();

	XMMATRIX matWorld = XMMatrixScaling(box.Extents.x, box.Extents.y, box.Extents.z);
	XMVECTOR position = XMLoadFloat3(&box.Center);
	matWorld.r[3] = XMVectorSelect(matWorld.r[3], position, g_XMSelect1110);

	DrawCube(batch, matWorld, color);

	batch->End();
	rm.FinishDrawGizmo();
}

void XM_CALLCONV Gizmo::DrawBounds(const DirectX::BoundingOrientedBox& bob, Color color)
{
	RenderingManager& rm = Core::GetInstance().GetRenderingManager();
	PrimitiveBatch<VertexPositionColor>* batch = rm.GetPrimitiveBatch();

	rm.ReadyForDrawGizmo();
	batch->Begin();

	XMMATRIX matWorld = XMMatrixRotationQuaternion(XMLoadFloat4(&bob.Orientation));
	XMMATRIX matScale = XMMatrixScaling(bob.Extents.x, bob.Extents.y, bob.Extents.z);
	matWorld = XMMatrixMultiply(matScale, matWorld);
	XMVECTOR position = XMLoadFloat3(&bob.Center);
	matWorld.r[3] = XMVectorSelect(matWorld.r[3], position, g_XMSelect1110);

	DrawCube(batch, matWorld, color);

	batch->End();
	rm.FinishDrawGizmo();
}

void XM_CALLCONV Gizmo::DrawBounds(const DirectX::BoundingSphere& sphere, Color color)
{
	RenderingManager& rm = Core::GetInstance().GetRenderingManager();
	PrimitiveBatch<VertexPositionColor>* batch = rm.GetPrimitiveBatch();

	rm.ReadyForDrawGizmo();
	batch->Begin();

	XMVECTOR origin = XMLoadFloat3(&sphere.Center);

	const float radius = sphere.Radius;
	XMVECTOR xaxis = g_XMIdentityR0 * radius;
	XMVECTOR yaxis = g_XMIdentityR1 * radius;
	XMVECTOR zaxis = g_XMIdentityR2 * radius;

	DrawRing(batch, origin, xaxis, zaxis, color);
	DrawRing(batch, origin, xaxis, yaxis, color);
	DrawRing(batch, origin, yaxis, zaxis, color);

	batch->End();
	rm.FinishDrawGizmo();
}

void XM_CALLCONV Gizmo::DrawCube(PrimitiveBatch<VertexPositionColor>* batch, CXMMATRIX matWorld, Color color)
{
	static const XMVECTORF32 s_verts[8] =
	{
		{ { { -1.f, -1.f, -1.f, 0.f } } },
		{ { {  1.f, -1.f, -1.f, 0.f } } },
		{ { {  1.f, -1.f,  1.f, 0.f } } },
		{ { { -1.f, -1.f,  1.f, 0.f } } },
		{ { { -1.f,  1.f, -1.f, 0.f } } },
		{ { {  1.f,  1.f, -1.f, 0.f } } },
		{ { {  1.f,  1.f,  1.f, 0.f } } },
		{ { { -1.f,  1.f,  1.f, 0.f } } }
	};

	static const WORD s_indices[] =
	{
		0, 1,
		1, 2,
		2, 3,
		3, 0,
		4, 5,
		5, 6,
		6, 7,
		7, 4,
		0, 4,
		1, 5,
		2, 6,
		3, 7
	};

	VertexPositionColor verts[8];
	for (size_t i = 0; i < 8; ++i)
	{
		XMVECTOR v = XMVector3Transform(s_verts[i], matWorld);
		XMStoreFloat3(&verts[i].position, v);
		verts[i].color = color.ToXMFLOAT4();
	}

	batch->DrawIndexed(D3D_PRIMITIVE_TOPOLOGY_LINELIST, s_indices, static_cast<UINT>(std::size(s_indices)), verts, 8);
}

void XM_CALLCONV Gizmo::DrawRing(PrimitiveBatch<VertexPositionColor>* batch, FXMVECTOR origin, FXMVECTOR majorAxis, FXMVECTOR minorAxis, Color color)
{
	static const size_t c_ringSegments = 32;
	VertexPositionColor verts[c_ringSegments + 1];

	FLOAT fAngleDelta = XM_2PI / float(c_ringSegments);
	XMVECTOR cosDelta = XMVectorReplicate(cosf(fAngleDelta));
	XMVECTOR sinDelta = XMVectorReplicate(sinf(fAngleDelta));
	XMVECTOR incrementalSin = XMVectorZero();

	static const XMVECTORF32 s_initialCos =
	{
		1.f, 1.f, 1.f, 1.f
	};
	XMVECTOR incrementalCos = s_initialCos.v;
	for (size_t i = 0; i < c_ringSegments; i++)
	{
		XMVECTOR pos = XMVectorMultiplyAdd(majorAxis, incrementalCos, origin);
		pos = XMVectorMultiplyAdd(minorAxis, incrementalSin, pos);
		XMStoreFloat3(&verts[i].position, pos);
		verts[i].color = color.ToXMFLOAT4();
		// Standard formula to rotate a vector.
		XMVECTOR newCos = incrementalCos * cosDelta - incrementalSin * sinDelta;
		XMVECTOR newSin = incrementalCos * sinDelta + incrementalSin * cosDelta;
		incrementalCos = newCos;
		incrementalSin = newSin;
	}
	verts[c_ringSegments] = verts[0];

	batch->Draw(D3D_PRIMITIVE_TOPOLOGY_LINESTRIP, verts, c_ringSegments + 1);
}

void Gizmo::DrawLines(GizmoMesh& lines, Color& color, Quaternion rotation)
{// SetCamera는 Scene에서 매 프레임 업데이트함
	//ID3D11DeviceContext* deviceContext = Core::GetInstance().GetRenderingManager().GetDeviceContext();

	//auto p = ResourceManager::GetBuiltInShader_Gizmo();
	//auto* gizmoVertexShader = p.first;
	//auto* gizmoPixelShader = p.second;

	//Core::GetInstance().GetRenderingManager().GetRenderingStateManager()->SetPrimitiveTopology_LineList(deviceContext);

	//// ???
	//XMMATRIX rMat = XMMatrixTranspose(XMMatrixRotationQuaternion(XMLoadFloat4(&rotation)));
	//renderer->transformationData.worldMatrix = rMat;
	////renderer->transformationData.worldMatrix = XMMatrixIdentity();
	//deviceContext->UpdateSubresource(renderer->transformationBuffer.Get(), 0, nullptr, &renderer->transformationData, 0, 0);


	//deviceContext->IASetInputLayout(gizmoVertexShader->GetInputLayout().Get());
	//deviceContext->VSSetShader(gizmoVertexShader->GetShader().Get(), nullptr, 0);
	//deviceContext->PSSetShader(gizmoPixelShader->GetShader().Get(), nullptr, 0);

	//deviceContext->IASetVertexBuffers(0, 1, lines.vertexBuffer.GetAddressOf(), &lines.vbStride, &lines.vbOffset);
	//deviceContext->IASetIndexBuffer(lines.indexBuffer.Get(), DXGI_FORMAT_R32_UINT, 0);

	//deviceContext->DrawIndexed(lines.indices.size(), 0, 0);

	//renderer->SetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
}

void Gizmo::DrawLine(Vector3 start, Vector3 end, Color color)
{
	/*DG::GizmoMesh line;
	line.vertices.push_back(DG::GizmoVertex{ start, color });
	line.vertices.push_back(DG::GizmoVertex{ end, color });
	line.indices.push_back(0);
	line.indices.push_back(1);
	line.CreateBuffer();

	DrawLines(line, color);*/
}

//void Gizmo::DrawBox(Vector3 center, float width, float depth, float height, Color color, Quaternion rotation)
//{
//	float w = width * 0.5f;
//	float d = depth * 0.5f;
//	float h = height * 0.5;
//
//	DG::GizmoMesh lines;
//	// 앞면 기준 좌상 -> 우상 -> 우하 -> 좌하
//	lines.vertices.push_back(DG::GizmoVertex{ Vector3{- w, + h, - d }, color });
//	lines.vertices.push_back(DG::GizmoVertex{ Vector3{+ w, + h, - d }, color });
//	lines.vertices.push_back(DG::GizmoVertex{ Vector3{+ w, - h, - d }, color });
//	lines.vertices.push_back(DG::GizmoVertex{ Vector3{- w, - h, - d }, color });
//	// 뒷면 기준 좌상 -> 우상 -> 우하 -> 좌하
//	lines.vertices.push_back(DG::GizmoVertex{ Vector3{+ w, + h, + d }, color });
//	lines.vertices.push_back(DG::GizmoVertex{ Vector3{- w, + h, + d }, color });
//	lines.vertices.push_back(DG::GizmoVertex{ Vector3{- w, - h, + d }, color });
//	lines.vertices.push_back(DG::GizmoVertex{ Vector3{+ w, - h, + d }, color });
//
//	std::vector<DWORD> _indices = {
//		0, 1,
//		1, 2,
//		2, 3,
//		3, 0,
//		0, 5,
//		5, 4,
//		4, 1,
//		4, 7,
//		7, 2,
//		7, 6,
//		6, 3,
//		6, 5
//	};
//	lines.indices.assign(_indices.begin(), _indices.end());
//
//	lines.CreateBuffer();
//
//	DrawLines(lines, color, center, rotation);
//}
//
//void Gizmo::DrawBox(Vector3 min, Vector3 max, Color color, Quaternion rotation)
//{
//	Vector3 center = (max + min) * 0.5f;
//	float width = max.x - min.x;
//	float depth = max.z - min.z;
//	float height = max.y - min.y;
//
//	DrawBox(center, width, depth, height, color, rotation);
//}

void Gizmo::DrawBoundingBoxRotated(Vector3 center, float width, float depth, float height, Matrix object_world_matrix, Color color)
{
	//float w = width;
	//float d = depth;
	//float h = height;

	//float cx = center.x;
	//float cy = center.y;
	//float cz = center.z;

	//DG::GizmoMesh lines;
	//// 앞면 기준 좌상 -> 우상 -> 우하 -> 좌하
	//lines.vertices.push_back(DG::GizmoVertex{ Vector3{cx-w, cy+h, cz-d }, color });
	//lines.vertices.push_back(DG::GizmoVertex{ Vector3{cx+w, cy+h, cz-d }, color });
	//lines.vertices.push_back(DG::GizmoVertex{ Vector3{cx+w, cy-h, cz-d }, color });
	//lines.vertices.push_back(DG::GizmoVertex{ Vector3{cx-w, cy-h, cz-d }, color });
	//// 뒷면 기준 좌상 -> 우상 -> 우하 -> 좌하
	//lines.vertices.push_back(DG::GizmoVertex{ Vector3{cx+w, cy+h, cz+d }, color });
	//lines.vertices.push_back(DG::GizmoVertex{ Vector3{cx-w, cy+h, cz+d }, color });
	//lines.vertices.push_back(DG::GizmoVertex{ Vector3{cx-w, cy-h, cz+d }, color });
	//lines.vertices.push_back(DG::GizmoVertex{ Vector3{cx+w, cy-h, cz+d }, color });

	//std::vector<DWORD> _indices = {
	//	0, 1,
	//	1, 2,
	//	2, 3,
	//	3, 0,
	//	0, 5,
	//	5, 4,
	//	4, 1,
	//	4, 7,
	//	7, 2,
	//	7, 6,
	//	6, 3,
	//	6, 5
	//};
	//lines.indices.assign(_indices.begin(), _indices.end());

	//lines.CreateBuffer();

	//DG::DX11Renderer* renderer = DG::Core::GetInstance().GetMainRenderer();
	//ComPtr<ID3D11DeviceContext> deviceContext = renderer->GetDeviceContext();

	//auto gizmoVertexShader = ResourceManager::GetGizmoVertexShader();
	//auto gizmoPixelShader = ResourceManager::GetGizmoPixelShader();


	//renderer->SetPrimitiveTopology(D3D10_PRIMITIVE_TOPOLOGY_LINELIST);

	//renderer->transformationData.worldMatrix = XMMatrixTranspose(object_world_matrix);
	////renderer->transformationData.worldMatrix = XMMatrixIdentity();
	//deviceContext->UpdateSubresource(renderer->transformationBuffer.Get(), 0, nullptr, &renderer->transformationData, 0, 0);


	//deviceContext->IASetInputLayout(gizmoVertexShader->GetInputLayout().Get());
	//deviceContext->VSSetShader(gizmoVertexShader->GetShader().Get(), nullptr, 0);
	//deviceContext->PSSetShader(gizmoPixelShader->GetShader().Get(), nullptr, 0);

	//deviceContext->IASetVertexBuffers(0, 1, lines.vertexBuffer.GetAddressOf(), &lines.vbStride, &lines.vbOffset);
	//deviceContext->IASetIndexBuffer(lines.indexBuffer.Get(), DXGI_FORMAT_R32_UINT, 0);

	//deviceContext->DrawIndexed(lines.indices.size(), 0, 0);

	//renderer->SetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
}

void Gizmo::DrawBoundingBox(Vector3 position, Vector3 scale, Quaternion rotation, Vector3 center, float width, float depth, float height, Color color)
{
	//float w = width;
	//float d = depth;
	//float h = height;

	//float cx = center.x;
	//float cy = center.y;
	//float cz = center.z;

	//DG::GizmoMesh lines;
	//// 앞면 기준 좌상 -> 우상 -> 우하 -> 좌하
	//lines.vertices.push_back(DG::GizmoVertex{ Vector3{cx - w, cy + h, cz - d }, color });
	//lines.vertices.push_back(DG::GizmoVertex{ Vector3{cx + w, cy + h, cz - d }, color });
	//lines.vertices.push_back(DG::GizmoVertex{ Vector3{cx + w, cy - h, cz - d }, color });
	//lines.vertices.push_back(DG::GizmoVertex{ Vector3{cx - w, cy - h, cz - d }, color });
	//// 뒷면 기준 좌상 -> 우상 -> 우하 -> 좌하
	//lines.vertices.push_back(DG::GizmoVertex{ Vector3{cx + w, cy + h, cz + d }, color });
	//lines.vertices.push_back(DG::GizmoVertex{ Vector3{cx - w, cy + h, cz + d }, color });
	//lines.vertices.push_back(DG::GizmoVertex{ Vector3{cx - w, cy - h, cz + d }, color });
	//lines.vertices.push_back(DG::GizmoVertex{ Vector3{cx + w, cy - h, cz + d }, color });

	//std::vector<DWORD> _indices = {
	//	0, 1,
	//	1, 2,
	//	2, 3,
	//	3, 0,
	//	0, 5,
	//	5, 4,
	//	4, 1,
	//	4, 7,
	//	7, 2,
	//	7, 6,
	//	6, 3,
	//	6, 5
	//};
	//lines.indices.assign(_indices.begin(), _indices.end());

	//lines.CreateBuffer();

	//DG::DX11Renderer* renderer = DG::Core::GetInstance().GetMainRenderer();
	//ComPtr<ID3D11DeviceContext> deviceContext = renderer->GetDeviceContext();

	//auto gizmoVertexShader = ResourceManager::GetGizmoVertexShader();
	//auto gizmoPixelShader = ResourceManager::GetGizmoPixelShader();

	//renderer->SetPrimitiveTopology(D3D10_PRIMITIVE_TOPOLOGY_LINELIST);

	//XMMATRIX sMat = XMMatrixScalingFromVector(scale.ToXMVECTOR());
	//XMMATRIX rMat = XMMatrixRotationQuaternion(rotation.ToXMVECTOR());
	//XMMATRIX tMat = XMMatrixTranslationFromVector(position.ToXMVECTOR());

	//renderer->transformationData.worldMatrix = XMMatrixTranspose(sMat * rMat * tMat);
	////renderer->transformationData.worldMatrix = XMMatrixIdentity();
	//deviceContext->UpdateSubresource(renderer->transformationBuffer.Get(), 0, nullptr, &renderer->transformationData, 0, 0);


	//deviceContext->IASetInputLayout(gizmoVertexShader->GetInputLayout().Get());
	//deviceContext->VSSetShader(gizmoVertexShader->GetShader().Get(), nullptr, 0);
	//deviceContext->PSSetShader(gizmoPixelShader->GetShader().Get(), nullptr, 0);

	//deviceContext->IASetVertexBuffers(0, 1, lines.vertexBuffer.GetAddressOf(), &lines.vbStride, &lines.vbOffset);
	//deviceContext->IASetIndexBuffer(lines.indexBuffer.Get(), DXGI_FORMAT_R32_UINT, 0);

	//deviceContext->DrawIndexed(lines.indices.size(), 0, 0);

	//renderer->SetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
}

void Gizmo::DrawCapsule(Vector3 center, float box_height, float box_width)
{

}

DOGE_NAMESPACE_END