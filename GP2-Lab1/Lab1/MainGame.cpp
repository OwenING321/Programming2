#include "MainGame.h"
#include <iostream>
#include <string>

MainGame::MainGame()
{
	GameState::PLAY;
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

void MainGame::drawGame()
{
	
	_gameDisplay.whateverIwant();

	Vertex vertices[] {
		Vertex(glm::vec3(-0.5, -0.5, 0)),
		Vertex(glm::vec3(0, 0.5, 0)),
		Vertex(glm::vec3(0.5, -0.5, 0)) 
	};

	mesh = new Mesh(vertices, 3);
	shader = new Shader("res/shader");
	
	shader->Bind(); //bind shader
	mesh->Draw();
	glEnd();

	_gameDisplay.swapBuffer();
}