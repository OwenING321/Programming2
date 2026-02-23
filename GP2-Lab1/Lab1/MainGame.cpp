#include "MainGame.h"
#include <iostream>
#include <string>

unsigned int indices[] = { 0, 1, 2 };
Transform transform;

MainGame::MainGame()
{

	GameState::PLAY;

	mesh = new Mesh();
	myCamera = Camera(); 
	

}

MainGame::~MainGame()
{
}

void MainGame::run()
{
	initSystems();
	gameLoop();
	
}

void MainGame::initSystems()
{
	_gameDisplay.initDisplay();
	std::cout << "Width: " << _gameDisplay.getWidth() << " Height: " << _gameDisplay.getHeight() << std::endl;

	mesh->loadModel("..\\res\\monkey3.obj"); //load model
	


	myCamera.initCamera(glm::vec3(0, 0, -5), 70.0f, (float)_gameDisplay.getWidth() / _gameDisplay.getHeight(), 0.01f, 1000.0f);


	counter = 0.0f;
	
}

void MainGame::gameLoop()
{
	while (_gameState != GameState::EXIT) {
		processInput();
		drawGame();
	}
}

void MainGame::processInput()
{
	SDL_Event event; 

	while (SDL_PollEvent(&event)) {

		switch(event.type)
		
	case SDL_QUIT:
		
		_gameState = GameState::EXIT;
		
	

	}

}

void MainGame::drawGame() //FIX THIS SCRIPT
{
	
	_gameDisplay.clearDisplay(0.0f,0.0f,0.0f,0.0f);


	Shader shader(".\\res\\shader"); //new shader
	Shader shader2(".\\res\\fog");
	Shader shader3(".\\res\\toon");
	Texture texture("..\\res\\bricks.jpg"); //load texture
	Texture texture1("..\\res\\Water.jpg"); //load texture

	transform.SetPos(glm::vec3(sinf(counter), 0.0, 0.0));
	transform.SetRot(glm::vec3(0.0, 0.0, counter * 5));
	transform.SetScale(glm::vec3(sinf(counter), sinf(counter), sinf(counter)));

	shader.Bind();
	shader.Update(transform, myCamera);
	shader2.Bind();
	shader2.Update(transform, myCamera);
	shader3.Bind();
	shader3.Update(transform, myCamera);
	texture.Bind(0);
	mesh->draw();
	counter = counter + 0.01f;

	glEnableClientState(GL_COLOR_ARRAY);
	glEnd();

	_gameDisplay.swapBuffer();

}


