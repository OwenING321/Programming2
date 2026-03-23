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

	mesh = new Mesh();
	mesh->loadModel("..\\res\\golf_ball.obj"); //load model
	texture = new Texture("..\\res\\bricks.jpg"); //load texture

	//shader = new Shader("..\\res\\shader");
//rimShader = new Shader("..\\res\\rim");
//fogShader = new Shader("..\\res\\fog");
//toonShader = new Shader("..\\res\\toon");

//texture = new Texture("..\\res\\Water.jpg");
//adsShader = new Shader("..\\res\\ads");
bumpMapping = new Texture("..\\res\\n.jpg");
bumpTexture = new Texture("..\\res\\rock.jpg");


bumpShader = new Shader();
bumpShader->init("..\\res\\bump.vert", "..\\res\\bump.frag");

	adsShader = new Shader();
	adsShader->init("..\\res\\ads.vert", "..\\res\\ads.frag");

	myCamera.initCamera(glm::vec3(0, 0, -5), 70.0f, (float)_gameDisplay.getWidth() / _gameDisplay.getHeight(), 0.01f, 1000.0f);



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


	transform.SetPos(glm::vec3(0.0, sinf(counter), 0.0));
	transform.SetRot(glm::vec3(0, (counter * 5), 0.0));
	transform.SetScale(glm::vec3(0.1, 0.1, 0.1));

}
void MainGame::Update()
{

	MonkeyMovement();

	counter = counter + 0.01f;
}

void MainGame::linkBumpMapping()
{
	GLuint diffuseLoc = glGetUniformLocation(bumpShader->ID(), "diffuse");
	GLuint normalLoc = glGetUniformLocation(bumpShader->ID(), "diffuse2");


	//set textures
	glActiveTexture(GL_TEXTURE0);
	bumpTexture->Bind(0);
	glUniform1i(diffuseLoc, 0);   // tell GLSL that "diffuse" = texture unit 0


	glActiveTexture(GL_TEXTURE1);
	bumpMapping->Bind(1);
	glUniform1i(normalLoc, 1);    // tell GLSL that "diffuse2" = texture unit 1

}

void MainGame::linkADS() {
	
	glm::vec3 lightPos(20.0f, 20.0f, 20.0f);
	glm::vec3 lightColor(1.0f, 1.0f, 1.0f);
	glm::vec3 objectColour(1.0f, 0.5f, 0.31f);

	glm::mat4 model = transform.GetModel();

	adsShader->setVec3("lightPos", lightPos);
	adsShader->setMat4("model", model);
	adsShader->setVec3("lightColour", lightColor);
	adsShader->setVec3("objectColour", objectColour);
}

void MainGame::drawGame() //FIX THIS SCRIPT
{
	
	_gameDisplay.clearDisplay(0.0f, 0.0f, 0.0f, 0.0f);


	glDrawArrays(GL_TRIANGLES, 0, 6);


	adsShader->Bind();
	adsShader->Update(transform, myCamera);
	//linkBumpMapping();
	linkADS();
	texture->Bind(0);
	mesh->draw();
	//texture->Bind(0);
	//quadMesh->draw();
	

	_gameDisplay.swapBuffer();

}


