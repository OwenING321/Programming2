#version 330 core

in vec3 FragPos; //frag Pos in world space
in vec3 FragNormal; // interpolated and transformed normal 

uniform vec3 lightPos;
uniform vec3 lightColour;
uniform vec3 objectColour;

out vec4 FragColour;


void main(){

 float ambientStrength = 0.5;

 vec3 ambient = ambientStrength * lightColour;

 vec3 normal = normalize(FragNormal);

vec3 lightDir = normalize(lightPos - FragPos);

float diffuselighting = max(dot(normal, lightDir), 0.0);

vec3 diff = diffuselighting * lightColour;

vec3 result = (diff * ambient) * objectColour;

FragColour = vec4(result, 0.50);



}
