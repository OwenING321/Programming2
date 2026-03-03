
#version 120

in vec3 normal;

void main(){

float intensity;
vec3 lightDir = vec3(0.0,0.0,1.0);
vec4 color;

intensity = dot(lightDir, normalize(normal)); 

if( intensity > 0.75) {
	color = vec4(1.0,0.5,0.5,1);

}
else if ( intensity >= 0.5) {

color = vec4( 1,0.2,0.2,1);
}

else if ( intensity >= 0.25){

color = vec4(1,0,0,1);

}
else{

color = vec4(0.7,0,0,1);
}

gl_FragColor = color; 

//Calc intensity

//change colour based on instensity
}