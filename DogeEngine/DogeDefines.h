#pragma once

using uint = unsigned int;

#define FLOAT_EPSILON (1.0E-6)

#define DOGE_NAMESPACE_BEGIN namespace DogeEngine{
#define DOGE_NAMESPACE_END }

template<class T>
inline void SafeDelete(T** ppTargetToDelete)
{
	if (*ppTargetToDelete != nullptr)
	{
		delete (*ppTargetToDelete);
		(*ppTargetToDelete) = nullptr;
	}
}


#define DIR_BIN(x) ("./" x)
#define DIR_BIN_W(x) (L"./" x)

#define DIR_DLL(x) ("./DLL/" x)
#define DIR_DLL_W(x) (L"./DLL/" x)

#define DIR_ASSET(x) ("./Assets/" x)
#define DIR_ASSET_W(x) (L"./Assets/" x)

#define DIR_BUILT_IN_ASSET(x) ("./BuiltInAssets/" x)
#define DIR_BUILT_IN_ASSET_W(x) (L"./BuiltInAssets/" x)

#ifdef _DEBUG
#define DIR_BUILT_IN_SHADER_W(x) (L"../DogeEngine/" x L".hlsl")
#else
#define DIR_BUILT_IN_SHADER_W(x) (L"./BuiltInAssets/Shader/" x L".cso")
#endif