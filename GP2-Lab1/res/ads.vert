
#version 330 core

layout(location = 0) in vec3 vertexPosition;
layout(location = 1) in vec3 normal;

uniform mat4 model; // model matrix
uniform mat4 transform; //(mvp matrix)

out vec3 FragPos;
out vec3 FragNormal;

void main(){


vec4 worldPos = model * vec4(vertexPosition, 1.0);

FragPos = worldPos.xyz;

FragNormal = normalize(mat3(transpose(inverse(model))) * normal);

gl_Position = transform * vec4(vertexPosition, 1.0);

}
