#version 330


uniform sampler2D diffuse; // a sampler tells the shader what kind of texture it will read from (1d,2d,3d, cube map) and How to interpret the data

in vec3 fragPos;
in vec3 fragNormal;
in vec3 viewDir;
in vec2 texCoordO;

uniform float rimIntensity;

 
out vec4 color; 

void main()
{



float rimFactor = 1.0 - pow(1.0 - max(dot(viewDir, fragNormal), 0.0), rimIntensity);
float rim = pow(rimFactor, 1.0) * rimIntensity; // Adjust the exponent to control the sharpness of the rim

vec4 baseColor = texture(diffuse, texCoordO); 


vec3 rimColor = vec3(1.0, 0.8, 1);
color = baseColor + vec4(rimColor * rim, 1.0);

}