#include "Display.h"


Display::Display()
{
	sdlWindow = nullptr; //initialise to generate null access violation for debugging. 
	float screenWidth = 1024;
	float screenHeight = 768;


}

Display::~Display()
{
	SDL_GL_DeleteContext(glContext);
	SDL_DestroyWindow(sdlWindow);
	SDL_Quit();

}

void Display::returnError(std::string errorString)
{
	cout << "error" << errorString << std::endl;
	cerr << "press any key to quit"; 
	
	if (glContext != nullptr) {
		SDL_GL_DeleteContext(glContext);
	}

	if (sdlWindow != nullptr) {
		SDL_DestroyWindow(sdlWindow);
	}
	SDL_Quit();

	
	

}

float Display::getWidth() {

	return this->screenWidth;

}

float Display::getHeight() {
	return this->screenHeight;

}

void Display::clearDisplay(float r, float g, float b, float a) {

	glClearColor(r, g, b, a);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // clear colour and depth buffer - set colour to colour defined in glClearColor


}

void Display::swapBuffer()
{
	(SDL_GL_SwapWindow(sdlWindow));
}

void Display::initDisplay()
{
	SDL_Init(SDL_INIT_EVERYTHING); 

	SDL_GL_SetAttribute(SDL_GL_RED_SIZE, 8); //min no of bits used to display colour
	SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE, 8);
	SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE, 8);
	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1); //Set double buffer

	(sdlWindow = SDL_CreateWindow("Game Window", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, (int)screenWidth, (int)screenHeight, SDL_WINDOW_OPENGL));
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_CULL_FACE);

	SDL_GLContext context = SDL_GL_CreateContext(sdlWindow);

	GLenum error = glewInit();

	if (sdlWindow == nullptr) returnError(string("failed"));

	if (context == nullptr) returnError(string("failed"));

	if (error != GLEW_OK) returnError(string("failed"));

	glClearColor(0.0f, 1.0f, 1.0f, 1.0f);
}