#include "Display.h"


Display::Display()
{
	_window = nullptr; //initialise to generate null access violation for debugging. 
	_screenWidth = 1024;
	_screenHeight = 768;


}

Display::~Display()
{
	SDL_GL_DeleteContext(contextHolder);
	SDL_DestroyWindow(_window);
	SDL_Quit();

}

void Display::returnError(std::string errorString)
{
	cout << "error" << errorString << std::endl;
	cerr << "press any key to quit"; 
	
	if (context != nullptr) {
		SDL_GL_DeleteContext(context);
	}

	if (_window != nullptr) {
		SDL_DestroyWindow(_window);
	}
	SDL_Quit();

	
	

}

void Display::whateverIwant() {

	glClearDepth(1.0);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // clear colour and depth buffer - set colour to colour defined in glClearColor


}

void Display::swapBuffer()
{
	(SDL_GL_SwapWindow(_window));
}

void Display::initDisplay()
{
	SDL_Init(SDL_INIT_EVERYTHING); 

	SDL_GL_SetAttribute(SDL_GL_RED_SIZE, 8); //min no of bits used to display colour
	SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE, 8);
	SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE, 8);
	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1); //Set double buffer

	(_window = SDL_CreateWindow("Game Window", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, _screenWidth, _screenHeight, SDL_WINDOW_OPENGL));

	SDL_GLContext context = SDL_GL_CreateContext(_window);

	GLenum error = glewInit();

	if (_window == nullptr) returnError(string("failed"));

	if (context == nullptr) returnError(string("failed"));

	if (error != GLEW_OK) returnError(string("failed"));

	glClearColor(0.0f, 1.0f, 1.0f, 1.0f);
}