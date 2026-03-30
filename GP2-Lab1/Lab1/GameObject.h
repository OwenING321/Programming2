#pragma once

#include "Mesh.h"
#include "Shader.h"
#include "Texture.h"


struct GameObject {

	Mesh* mesh;
	Shader* shader;
	Texture* texture;
	Transform transform;

	Texture* diffuse;
	Texture* normalMap;


};