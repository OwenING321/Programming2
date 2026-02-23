


in vec3 normal;

void main(){

float intensity;
vec3 lightDir;
vec4 color;

intensity = dot(lightDir, normal); 

if( intensity > 0.75f) {
	color = vec4(1.0,0.5,0.5,1);

}
else if ( intensity >= 50) {

color = vec4( 1,0.2,0.2,1);
}

else if ( intensity >= 35){

color = vec4(1,0,0,1);

}
else{

color = vec4(0.7,0,0,1);
}

gl_FragColor = color; 

//Calc intensity

//change colour based on instensity
}