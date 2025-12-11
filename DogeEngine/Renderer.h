#pragma once
#include "DogeDefines.h"
#include "Component.h"

DOGE_NAMESPACE_BEGIN

class Renderer : public Component
{
public:
	virtual void Render() abstract;
};

DOGE_NAMESPACE_END