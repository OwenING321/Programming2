#include "Mesh.h"

Mesh::Mesh(Vertex* vertices, unsigned int numVertices) {

	drawCount = numVertices; 
	glGenVertexArrays(1, &vertexArrayObject); // Generate 1 vertex array and set storage location

	glBindVertexArray(vertexArrayObject); //bind the vertex array object so we can work with it

	glGenBuffers(NUM_BUFFERS, vertexArrayBuffers); //generate buffers based on array

	glBindBuffer(GL_ARRAY_BUFFER, vertexArrayBuffers[POSITION_VERTEXBUFFER]); //bind the buffer and pass the data so we can work on the buffer in our specialised location.

	glBufferData(GL_ARRAY_BUFFER, numVertices * sizeof(vertices[0]), vertices, GL_STATIC_DRAW); //Specify the type of data, size of data, starting address of data and where to store data

	glEnableVertexAttribArray(0); //Tell openGL how many attributes are in our object

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0); //Description for Open GL. Which array are we working with? how many vertices? Type of data? Normalise? And string stuff

	glBindVertexArray(0); //unbind the buffer



}
Mesh::~Mesh() {

	glDeleteVertexArrays(1, &vertexArrayObject); //delete arrays we generated

}
void Mesh::Draw() {

	glBindVertexArray(vertexArrayObject); // bind array

	glDrawArrays(GL_TRIANGLES, 0, drawCount); //draw

	glBindVertexArray(0); //unbind

}