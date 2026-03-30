
#version 330 core

layout(location = 0) in vec3 VertexPosition;
layout(location = 2) in vec3 VertexNormal;

uniform mat4 model; // model matrix
uniform mat4 transform; //(mvp matrix)

out vec3 FragPos;
out vec3 FragNormal;

void main(){


FragPos = vec3(model * vec4(VertexPosition, 1.0));

FragNormal = normalize(mat3(transpose(inverse(model))) * VertexNormal);

gl_Position = transform * vec4(VertexPosition, 1.0);

}
