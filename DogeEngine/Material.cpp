#include "Material.h"
#include "Texture.h"
#include "ResourceManager.h"
#include "VertexShader.h"
#include "PixelShader.h"

DOGE_NAMESPACE_BEGIN

Material::Material()
{
	auto p = ResourceManager::GetBuiltInShader_DeferredPBR();
	vertex_shader = p.first;
	pixel_shader = p.second;
	base_color_map = ResourceManager::GetDefaultTextureWhite();
}

Material::~Material() {}


DOGE_NAMESPACE_END