

#version 400

layout (location = 0) in vec3 VertexPosition;
layout (location = 0) in vec2 TextCoords;


uniform mat4 transform; //uniform to hold transform 

out vec2 TextCoordsO; //(textCoords Out)

void main (){



 gl_Position = transform * vec4(VertexPosition, 1.0); //set render positions 

 TextCoordsO = TextCoords; //send the texture coordinates to frag shader
}