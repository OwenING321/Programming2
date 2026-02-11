#include "Mesh.h"

Mesh::Mesh(Vertex* vertices, unsigned int numVertices) {

	drawCount = numVertices; 
	


	positions.reserve(numVertices); // reserve the all the space needed to hold our data
	textCoords.reserve(numVertices);

	for (int i = 0; i < numVertices; i++) {

		positions.push_back(vertices[i].pos);
		textCoords.push_back(vertices[i].texCoord);

	}


	// --Generate both Buffers --
	glGenBuffers(NUM_BUFFERS, vertexArrayBuffers); //generate our buffers based of our array



	// --- Position Buffer ---
	glBindBuffer(GL_ARRAY_BUFFER, vertexArrayBuffers[POSITION_VERTEXBUFFER]); //tell opengl what type of data the buffer is 
	
	
	//After binding, move data to the gpu, type of data, size of data, starting address of data, and where we store the data
	glBufferData(GL_ARRAY_BUFFER, numVertices * sizeof(positions[0]), &positions[0], GL_STATIC_DRAW);

	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);//Description for Open GL. Which array are we working with? how many vertices? Type of data? Normalise? And string stuff



	// ---TEXCOORD BUFFER ----
	glBindBuffer(GL_ARRAY_BUFFER, vertexArrayBuffers[TEXCOORD_VB]); //tell opengl what data it is 

	glBufferData(GL_ARRAY_BUFFER, numVertices * sizeof(textCoords[0]), &textCoords[0],
		GL_STATIC_DRAW);

	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 0, 0);

	glBindVertexArray(0); // unbind our VAO

	//Generate buffer - Bind Buffer - Move to GPU - Describe data for OPENGL - Tell Open GL the data the buffer is 






}
Mesh::~Mesh() {

	glDeleteVertexArrays(1, &vertexArrayObject); //delete arrays we generated

}
void Mesh::Draw() {

	glBindVertexArray(vertexArrayObject); // bind array

	glDrawArrays(GL_TRIANGLES, 0, drawCount); //draw

	glBindVertexArray(0); //unbind

}