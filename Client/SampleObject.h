#pragma once
#include "DogeEngine.h"

class SampleObject : public Object
{
	MeshRenderer* mRenderer;
public:
	void Awake() override;
	void Update() override;
};

