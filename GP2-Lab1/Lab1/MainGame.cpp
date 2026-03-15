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
	bumpShader = new Shader("..\\res\\bump");
	texture = new Texture("..\\res\\Water.jpg");

	bumpMapping = new Texture("..\\res\\n.jpg");
	bumpTexture = new Texture("..\\res\\rock.jpg");

	counter = 0.0f;

	
	Vertex vertices[] = {
	Vertex(glm::vec3(-1.0,  1.0, 0), glm::vec2(0.0, 1.0)),
	Vertex(glm::vec3(1.0,  1.0, 0), glm::vec2(1.0, 1.0)),
	Vertex(glm::vec3(-1.0, -1.0, 0), glm::vec2(0.0, 0.0)),

	Vertex(glm::vec3(-1.0, -1.0, 0), glm::vec2(0.0, 0.0)),
	Vertex(glm::vec3(1.0,  1.0, 0), glm::vec2(1.0, 1.0)),
	Vertex(glm::vec3(1.0, -1.0, 0), glm::vec2(1.0, 0.0))
	};


	quadMesh = new Mesh();
	quadMesh->init(vertices, 6, indices, 6);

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

void MainGame::MonkeyMovement() {


	//transform.SetPos(glm::vec3(sinf(counter), 0.0, 0.0));
	//transform.SetRot(glm::vec3(0.0, 0.0, counter * 5));
	//transform.SetScale(glm::vec3(sinf(counter), sinf(counter), sinf(counter)));

}
void MainGame::Update()
{

	MonkeyMovement();

	counter = counter + 0.01f;
}

void MainGame::linkBumpMapping()
{
	GLuint diffuseLoc = glGetUniformLocation(bumpShader->getID(), "diffuse");
	GLuint normalLoc = glGetUniformLocation(bumpShader->getID(), "diffuse2");


	//set textures
	glActiveTexture(GL_TEXTURE0);
	bumpTexture->Bind(0);
	glUniform1i(diffuseLoc, 0);   // tell GLSL that "diffuse" = texture unit 0


	glActiveTexture(GL_TEXTURE1);
	bumpMapping->Bind(1);
	glUniform1i(normalLoc, 1);    // tell GLSL that "diffuse2" = texture unit 1

}

void MainGame::drawGame() //FIX THIS SCRIPT
{
	
	_gameDisplay.clearDisplay(0.0f, 0.0f, 0.0f, 0.0f);

	glDrawArrays(GL_TRIANGLES, 0, 6);


	bumpShader->Bind();
	bumpShader->Update(transform, myCamera);
	linkBumpMapping();
	/*texture->Bind(0);*/
	//mesh->draw();

	quadMesh->draw();
	

	_gameDisplay.swapBuffer();

}


