#version 400


// Getting the position and texture coordinates from the vertex buffer object (VBO) and sending them to the fragment shader.

layout (location = 0) in vec3 position;  // glBindAttribLocation(program, 0, "position");
layout (location = 1) in vec3 normal_in; // glBindAttribLocation(program, 1, "texCoord"); 


out vec3 normal; // send texture coordinates to the fragment shader

uniform mat4 transform; 

void main(){

normal = normal_in;
gl_Position = transform * vec4(position, 1.0);
}