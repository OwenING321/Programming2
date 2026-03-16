#version 330 core

in vec3 FragPos; //frag Pos in world space
in vec3 FragNormal; // interpolated and transformed normal 

uniform vec3 lightPos;
uniform vec3 lightColour;
uniform vec3 objectColour;

out vec4 FragColour;


void main(){

uniform vec3 ambientStrength = vec3(0.1, 0.1, 0.1);

vec3 ambientLight = ambientStrength * lightColour;

float diffuselighting = max(0.0, dot(FragNormal, lightPos));

vec3 result = diffuselighting * ambientLight * objectColour;

FragColour = vec4(result, 1.0);



}
