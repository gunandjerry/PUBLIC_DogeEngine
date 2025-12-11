#pragma once
#include "DogeDefines.h"
#include "Vector3.h"
#include "Texture.h"

DOGE_NAMESPACE_BEGIN

class Billboard
{
public:
	Vector3 position{ 0, 0, 0 };
	Vector3 scale{ 1, 1, 1 };
	float rotation_degree{ 0 };

	//Color albedo{ 1, 1, 1, 1 };
	class BillboardMesh* mesh{ nullptr };
	Texture* texture{ nullptr };
};

DOGE_NAMESPACE_END

using Billboard = DogeEngine::Billboard;
