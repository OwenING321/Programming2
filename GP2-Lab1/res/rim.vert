#version 400

layout (location = 0) in vec3 position;
layout (location = 1) in vec2 texCoord;
layout (location = 2) in vec3 Normal;


uniform vec3 camPos; 
uniform mat4 transform; 
uniform mat4 model; 

out vec2 texCoordO;

 out vec3 fragPos;
 out vec3 fragNormal;
 out vec3 viewDir;

void main()

{

vec4 worldPos = model * vec4(position, 1.0);

fragPos = worldPos.xyz;


fragNormal = normalize(mat3(transpose(inverse(model))) * Normal);

viewDir = normalize(camPos - fragPos);

texCoordO = texCoord;

gl_Position = transform * vec4(position, 1.0);


}
