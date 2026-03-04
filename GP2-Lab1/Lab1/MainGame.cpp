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
	delete shader;
	delete fogShader;
	delete toonShader;
	delete texture;
	delete mesh;	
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

	shader = new Shader("..\\res\\shader");
	rimShader = new Shader("..\\res\\rim");
	fogShader = new Shader("..\\res\\fog");
	toonShader = new Shader("..\\res\\toon");
	texture = new Texture("..\\res\\Water.jpg");

	counter = 0.0f;
	
}

void MainGame::gameLoop()
{
	while (_gameState != GameState::EXIT) {
		processInput();
		Update();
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

void MainGame::Update()
{

	transform.SetPos(glm::vec3(sinf(counter), 0.0, 0.0));
	transform.SetRot(glm::vec3(0.0, 0.0, counter * 5));
	transform.SetScale(glm::vec3(sinf(counter), sinf(counter), sinf(counter)));

	counter = counter + 0.01f;
}

void MainGame::drawGame() //FIX THIS SCRIPT
{
	
	_gameDisplay.clearDisplay(0.0f, 0.0f, 0.0f, 0.0f);

	rimShader->Bind();
	rimShader->Update(transform, myCamera);

	texture->Bind(0);
	mesh->draw();
	

	_gameDisplay.swapBuffer();

}


