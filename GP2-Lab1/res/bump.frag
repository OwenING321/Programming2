#version 400

in vec2 TextCoordsO; //read in texture coords

uniform sampler2D diffuse, diffuse2; //create 2 sampler 2d uniforms for texture data

out vec4 fragColour;

float diffuseContribution;



void main(){



fragColour = texture(diffuse, TextCoordsO); 


vec3 normal = texture(diffuse2, TextCoordsO).rbg;

vec3 base = texture(diffuse, TextCoordsO).rbg;

vec3 colour = base* vec3(0.2, 1, 0.2);

vec3 ambient = 0.8 * colour;

vec3 lightDir = vec3(0.5,0.5,1);

diffuseContribution = dot(lightDir, normalize(normal));

float diff = max(diffuseContribution, 0); //Use max to not light the negative values

vec3 diffusey = diff * colour;

vec3 finalForm = ambient + diffusey;

fragColour = vec4(finalForm, 1);

}