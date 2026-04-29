#version 330 core

in vec3 FragPos; //frag Pos in world space
in vec3 FragNormal; // interpolated and transformed normal 
in vec2 TexCoord;

uniform vec3 lightPos;
uniform vec3 lightColour;
uniform sampler2D diffuseTexture;

out vec4 FragColour;


void main(){

//ADS

 float ambientStrength = 0.6;

 vec3 ambient = ambientStrength * lightColour;

 vec3 normal = normalize(FragNormal);

vec3 lightDir = normalize(lightPos - FragPos);

float diffuselighting = max(dot(normal, lightDir), 0.0);

vec3 diff = diffuselighting * lightColour;

vec3 texColour = texture(diffuseTexture, TexCoord).rgb;

vec3 adsResult = (diff + ambient) * texColour;





// colour change based on height

vec3 lowestYColour = vec3(1, 1, 1); //White

vec3 highestYColour = vec3(1,0,0); //Blue

float height = FragPos.y;

float shaderBlend = clamp((height - 5) / 20.0, 0.0, 1.0); 

vec3 heightColour = mix(lowestYColour, highestYColour, shaderBlend); // blends colours

vec3 finalColour = mix(adsResult, heightColour, shaderBlend); // include adsShader

//Final output
FragColour = vec4(finalColour, 1.0);
}


