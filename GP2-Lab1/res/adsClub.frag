#version 330 core

in vec3 FragPos; //frag Pos in world space
in vec3 FragNormal; // interpolated and transformed normal 
in vec2 TexCoord;

uniform vec3 lightPos;
uniform vec3 lightColour;
uniform sampler2D diffuseTexture;

out vec4 FragColour;


void main(){

 float ambientStrength = 0.8;

 vec3 ambient = ambientStrength * lightColour;

 vec3 normal = normalize(FragNormal);

vec3 lightDir = normalize(lightPos - FragPos);

float diffuselighting = max(dot(normal, lightDir), 0.0);

vec3 diff = diffuselighting * lightColour;

vec3 texColour = texture(diffuseTexture, TexCoord).rgb;

vec3 adsResult = (diff * ambient) * texColour;


float intensity;
vec4 color;
vec3 toonColour; 

intensity = dot(lightDir, normalize(normal)); 

if( intensity > 0.75) {
	toonColour = vec3(0.72, 0.26, 0.26); //LIGHT Red

}
else if ( intensity >= 0.5) {

toonColour = vec3(0.72, 0.13, 0.13); //dark red
}

else if ( intensity >= 0.25){

toonColour = vec3(0.83, 0.02, 0.02); //solid blue

}
else{

toonColour = vec3(1, 0, 0); //red
}

// colour change based on height

float height = FragPos.y;

float shaderBlend = clamp((height + 6.1) / 20.0, 0.0, 1.0); // +6.1 to shift to ground level

vec3 heightColour = mix(adsResult, toonColour, shaderBlend); // blends both shaders

//Final output
FragColour = vec4(heightColour, 1.0);

}
