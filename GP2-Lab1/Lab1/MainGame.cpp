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
	
	_gameDisplay.clearDisplay();

	Vertex vertices[] { //Brick triangle
		Vertex(glm::vec3(-0.5, -0.5, 0), glm::vec2(0.0,0.0)),
		Vertex(glm::vec3(0, 0.5, 0), glm::vec2(0.5, 1.0)),
		Vertex(glm::vec3(0.5, -0.5, 0), glm::vec2(1.0, 0.0))
	};

	Vertex vertices2[]{ //Water Triangle
		Vertex(glm::vec3(0.5, -0.5, 0), glm::vec2(0.0,1.0)),
		Vertex(glm::vec3(0.5, 0.5, 0), glm::vec2(0.5, 1.0)),
		Vertex(glm::vec3(0.5, -0.5, 0), glm::vec2(2.0, 0.0))
	};

	Mesh mesh(vertices, sizeof(vertices) / sizeof(vertices[0])); //size calcuated by number of bytes of an array / no bytes of one element
	Mesh mesh2(vertices, sizeof(vertices2) / sizeof(vertices2[0])); //size calcuated by number of bytes of an array / no bytes of one element

	Shader shader(".\\res\\shader"); //new shader

	Texture texture("..\\res\\bricks.jpg"); //load texture

	Texture texture2("..\\res\\Water.jpg"); //load texture

	Transform transform;
	transform.SetPos(glm::vec3(sinf(counter), 0.0, 0.0));
	transform.SetRot(glm::vec3(0.0, 0.0, counter * 5));
	transform.SetScale(glm::vec3(sinf(counter), sinf(counter), sinf(counter)));

	Transform transform2;
	transform2.SetPos(glm::vec3(sinf(-counter), 0.0, 0.0));
	transform2.SetRot(glm::vec3(0.0, 0.0, -counter * 5));
	transform2.SetScale(glm::vec3(sinf(-counter), sinf(-counter), sinf(-counter)));


	shader.Bind();
	shader.Update(transform);
	texture.Bind(0);
	mesh.Draw();

	shader.Update(transform2);
	texture2.Bind(0);
	mesh2.Draw();

	counter = counter + 0.01f;

	glEnableClientState(GL_COLOR_ARRAY);

	glEnd();

	_gameDisplay.swapBuffer();
}


