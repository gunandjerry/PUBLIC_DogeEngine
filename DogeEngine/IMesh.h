#pragma once
#include "DogeDefines.h"

DOGE_NAMESPACE_BEGIN

class IMesh
{
public:
	virtual uint* GetVertexBufferStride() abstract;
	virtual uint* GetVertexBufferOffset() abstract;

	virtual uint GetIndicesSize() abstract;

	virtual class ID3D11Buffer* GetVertexBuffer() abstract;
	virtual class ID3D11Buffer* GetIndexBuffer() abstract;
	virtual class ID3D11Buffer** GetVertexBufferAddress() abstract;
	virtual class ID3D11Buffer** GetIndexBufferAddress() abstract;
};

DOGE_NAMESPACE_END