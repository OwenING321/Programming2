#version 400

layout (location = 0) in vec3 VertexPosition;
layout (location = 1) in vec3 Normal;

uniform mat4 transform;

out vec4 v_pos; 
out vec3 v_norm;

void main()
{
	v_norm = Normal;
	v_pos = transform * vec4(VertexPosition, 1.0);
	gl_Position = transform * vec4(VertexPosition, 1.0);
}
