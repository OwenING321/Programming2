
layout (location = 0) in vec3 Position;
layout (location = 1) in vec3 Normals;

out vec3 normal;
uniform mat4 transform; 


void main(){

normal = Normals;
gl_positions = transform * vec4(VertexPosition, 1.0);
}