#pragma once
#include <glm\glm.hpp>
#include <GL\glew.h>
#include <vector>

class Vertex
{

public:
	Vertex(const glm::vec3& pos, const glm::vec2& texCoord)
	{
		this->pos = pos;
		this->texCoord = texCoord; 
	}
	glm::vec3 pos;
	glm::vec2 texCoord;

protected:

private:
	
};



class Mesh
{
public:
	Mesh(Vertex* vertices, unsigned int numVertices);
	~Mesh();

	void Draw();
private:
	
	enum
	{
		POSITION_VERTEXBUFFER,
		TEXCOORD_VB,
		NUM_BUFFERS
	};
	//GL - Uninitlilised - Int = GLuint

	GLuint vertexArrayObject; 
	GLuint vertexArrayBuffers[NUM_BUFFERS]; // create our array of buffers

	std::vector<glm::vec3> positions; //holds the position data
	std::vector<glm::vec2>textCoords; //Holds the texture coordinate data 

	unsigned int drawCount; //how much of the vertexArrayObject do we want to draw
};

