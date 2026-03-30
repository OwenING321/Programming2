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

	adsBallShader = new Shader();
	adsBallShader->init("..\\res\\adsBall.vert", "..\\res\\adsBall.frag"); //load shader

	adsGroundShader = new Shader();
	adsGroundShader->init("..\\res\\adsGround.vert", "..\\res\\adsGround.frag");


	

	shaders.push_back(adsShader);
	shaders.push_back(rimShader);
	shaders.push_back(fogShader);	
	shaders.push_back(toonShader);
	shaders.push_back(bumpShader);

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

	ground.mesh = new Mesh();
	ground.mesh->loadModel("..\\res\\ground.obj"); //load model
	ground.shader = bumpShader; //load shader
	ground.normalMap = bumpMapping; //GET GRASS TEXTURE
	ground.diffuse = bumpTexture; //GET GRASS BUMP MAPPING

	ball.mesh = new Mesh();
	ball.mesh->loadModel("..\\res\\golf_ball.obj"); //load model
	ball.shader = adsShader;
	ball.texture = texture; //GET BALL TEXTURE
	




	myCamera.initCamera(glm::vec3(0, 0, -5), 70.0f, (float)_gameDisplay.getWidth() / _gameDisplay.getHeight(), 0.01f, 1000.0f);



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

void MainGame::objTransform() {


	//Set ground transform

	ground.transform.SetPos(glm::vec3(0, 0, 0));
	ground.transform.SetRot(glm::vec3(180, 0, 180));
	ground.transform.SetScale(glm::vec3(0.01, 0.01, 0.01));

	//Set club transform




	//Set ball transform

	ball.transform.SetPos(glm::vec3(0.0, sinf(counter), 0.0));
	ball.transform.SetRot(glm::vec3(0, (counter * 5), 0.0));
	ball.transform.SetScale(glm::vec3(0.1, 0.1, 0.1));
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

	objTransform();

	KeyInput();

	counter = counter + 0.01f;
}

void MainGame::linkBumpMapping(const GameObject& obj)
{
	GLuint diffuseLoc = glGetUniformLocation(bumpShader->ID(), "diffuse");
	GLuint normalLoc = glGetUniformLocation(bumpShader->ID(), "diffuse2");


	//set textures
	glActiveTexture(GL_TEXTURE0);
	obj.diffuse->Bind(0);
	glUniform1i(diffuseLoc, 0);   // tell GLSL that "diffuse" = texture unit 0


	glActiveTexture(GL_TEXTURE1);
	obj.normalMap->Bind(1);
	glUniform1i(normalLoc, 1);    // tell GLSL that "diffuse2" = texture unit 1

}

void MainGame::linkADS(const GameObject& obj) {
	
	glm::vec3 lightPos(20.0f, 20.0f, 20.0f);
	glm::vec3 lightColor(1.0f, 1.0f, 1.0f);
	glm::vec3 objectColour(1.0f, 0.5f, 0.31f);

	

	obj.shader->setVec3("lightPos", lightPos);
	obj.shader->setVec3("lightColour", lightColor);
	obj.shader->setVec3("objectColour", objectColour);

	obj.shader->setMat4("model", obj.transform.GetModel());
}

void MainGame::drawGame() //FIX THIS SCRIPT
{
	
	_gameDisplay.clearDisplay(0.2f, 0.4f, 0.9f, 1.0f);


	//glDrawArrays(GL_TRIANGLES, 0, 6);
	DrawObjects(ground);
	DrawObjects(ball);
	
	
										//	shaders[currentShader]->Bind();               //saving for later
										//	shaders[currentShader]->Update(transform, myCamera); //saving for later (Maybe golf club shader switch)

	//linkBumpMapping();
	
	

	//texture->Bind(0);
	//quadMesh->draw();


	_gameDisplay.swapBuffer();

}

void MainGame::DrawObjects(const GameObject& obj) {


	obj.shader->Bind();
	obj.shader->Update(obj.transform, myCamera);
	
	if (obj.shader == adsShader) {
		linkADS(obj);
	}

	if (obj.shader == bumpShader) {
		linkBumpMapping(obj);

	}

	if (obj.diffuse) {
		obj.diffuse->Bind(0);
	}

	if (obj.texture) { 
		obj.texture->Bind(0);
	}

	obj.mesh->draw();

	
}


