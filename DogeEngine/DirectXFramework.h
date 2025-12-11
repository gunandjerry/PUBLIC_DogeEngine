#pragma once
#include <exception>

//#include <d2d1_1.h>
//#include <d2d1_1helper.h>
//#include <d2d1effects.h>
//#include <d2d1effecthelpers.h>

#include <d3d11.h>
#include <d3dcompiler.h>
#include <DirectXMath.h>
#include <DirectXPackedVector.h>
#include <DirectXCollision.h>
using namespace DirectX;
using namespace DirectX::PackedVector;

#include <dwrite.h> // DirectWrite
#include <dwrite_3.h>
#include <wincodec.h> // WIC
#include <wrl/client.h> // ComPtr
using Microsoft::WRL::ComPtr;

// DirectX Toolkit
//#include <SimpleMath.h>
#include <GeometricPrimitive.h>
#include <PrimitiveBatch.h>
#include <VertexTypes.h>
#include <Effects.h>
#include <CommonStates.h>
#include <GamePad.h>
// DirectX Tex
#include <DirectXTex/DirectXTex.h>


// ---------------------- Static Libraries ----------------------
// directX
//#pragma comment(lib, "d2d1.lib") // D3D 텍스쳐를 쓰면 돼서 굳이 필요 없음
//#pragma comment(lib, "dxguid.lib") // 구식, DXSDK 사라진 뒤론 없어도 됨
#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "d3dcompiler.lib") // 셰이더 컴파일러
#pragma comment(lib, "dwrite.lib")
// directX toolkit
#pragma comment(lib, "DirectXTK.lib")
// directX tex
#ifdef _DEBUG
#pragma comment(lib, "DirectXTex_d.lib")
#else
#pragma comment(lib, "DirectXTex.lib")
#endif


template<class Interface>
inline void SafeRelease(Interface** ppInterfaceToRelease)
{
	if (*ppInterfaceToRelease != nullptr)
	{
		(*ppInterfaceToRelease)->Release();
		(*ppInterfaceToRelease) = nullptr;
	}
}
inline void ThrowIfFailed(HRESULT hr)
{
	if (FAILED(hr))
	{
		throw std::exception();
	}
}