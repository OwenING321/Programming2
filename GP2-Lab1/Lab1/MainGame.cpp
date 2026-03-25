#include "MainGame.h"
#include <iostream>
#include <string>

unsigned int indices[] = { 0, 1, 2 };
Transform transform;
std::vector<Shader*> shaders;
int currentShader = 0;

MainGame::MainGame()
{

	GameState::PLAY;

	mesh = new Mesh();
	myCamera = Camera(); 
	shader = new Shader();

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
	mesh->loadModel("..\\res\\monkey3.obj"); //load model
	texture = new Texture("..\\res\\bricks.jpg"); //load texture

	


//texture = new Texture("..\\res\\Water.jpg");
//adsShader = new Shader("..\\res\\ads");


	bumpMapping = new Texture("..\\res\\n.jpg");
	bumpTexture = new Texture("..\\res\\rock.jpg");


	fogShader = new Shader();
	fogShader->init("..\\res\\fog.vert", "..\\res\\fog.frag"); //Fog Shader

	toonShader = new Shader();
	toonShader->init("..\\res\\toon.vert", "..\\res\\toon.frag"); //Toon Shader


	rimShader = new Shader();
	rimShader->init("..\\res\\rim.vert", "..\\res\\rim.frag"); //Rim Shader

	shader = new Shader();
	shader->init("..\\res\\shader.vert", "..\\res\\shader.frag"); //Basic Shader

	bumpShader = new Shader();
	bumpShader->init("..\\res\\bump.vert", "..\\res\\bump.frag"); //Bump Shader



	adsShader = new Shader();
	adsShader->init("..\\res\\ads.vert", "..\\res\\ads.frag"); //ads Shader



	shaders.push_back(adsShader);
	shaders.push_back(rimShader);
	shaders.push_back(fogShader);	
	shaders.push_back(toonShader);
	shaders.push_back(bumpShader);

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
	transform.SetScale(glm::vec3(1, 1, 1));

}

void MainGame::KeyInput() {

	const Uint8* state = SDL_GetKeyboardState(NULL);
	bool spaceDown = state[SDL_SCANCODE_SPACE];

	if (spaceDown)
	{
		currentShader++;
			if (currentShader >= shaders.size())
			{
				currentShader = 0;
			}
	}

}
void MainGame::Update()
{

	MonkeyMovement();

	KeyInput();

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


	//glDrawArrays(GL_TRIANGLES, 0, 6);


	shaders[currentShader]->Bind();
	shaders[currentShader]->Update(transform, myCamera);

	//linkBumpMapping();
	linkADS();
	texture->Bind(0);
	mesh->draw();
	//texture->Bind(0);
	//quadMesh->draw();


	_gameDisplay.swapBuffer();

}


