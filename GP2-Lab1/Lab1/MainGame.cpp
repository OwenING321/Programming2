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

	glEnable(GL_CULL_FACE);
	glCullFace(GL_BACK);
	glFrontFace(GL_CCW); 

	initTextures();
	initShaders();
	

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
	ball.shader = adsBallShader; //load shader
	ball.diffuse = clubDiffuse; //GET BALL DIFFUSE
	ball.texture = texture; //GET BALL TEXTURE
	


	club.mesh = new Mesh();
	club.mesh->loadModel("..\\res\\iron.obj"); //load model
	club.shader = adsIronShader; 
	club.diffuse = clubDiffuse;
	club.texture = clubTexture;
	

	myCamera.initCamera(glm::vec3(0, 2, -20), 70.0f, (float)_gameDisplay.getWidth() / _gameDisplay.getHeight(), 0.01f, 1000.0f);



	counter = 0.0f;

	

}



void MainGame::initShaders()
{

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

	adsIronShader = new Shader();
	adsIronShader->init("..\\res\\adsClub.vert", "..\\res\\adsClub.frag");



	shaders.push_back(adsShader);
	shaders.push_back(rimShader);
	shaders.push_back(fogShader);
	shaders.push_back(toonShader);
	shaders.push_back(bumpShader);
	shaders.push_back(adsBallShader);
	shaders.push_back(adsGroundShader);
	shaders.push_back(adsIronShader);

}

void MainGame::initTextures()
{

	texture = new Texture("..\\res\\bricks.jpg"); //load texture
	bumpMapping = new Texture("..\\res\\n.jpg");
	bumpTexture = new Texture("..\\res\\rock.jpg");
	clubDiffuse = new Texture("..\\res\\golf_diffuse.jpg");
	clubTexture = new Texture("..\\res\\golf_Texture.jpg");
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

void MainGame::objTransform() { //Set initial object positions


	//Set ground transform

	ground.transform.SetPos(glm::vec3(0, -2, 0));
	ground.transform.SetRot(glm::vec3(0, 0, 0));
	ground.transform.SetScale(glm::vec3(0.1, 0.1, 0.1));

	//Set club transform

	club.transform.SetPos(glm::vec3(3 ,0, 0.0));
	club.transform.SetRot(glm::vec3(0 ,0, 0));
	club.transform.SetScale(glm::vec3(0.2, 0.2, 0.2));


	//Set ball transform

	ball.transform.SetPos(glm::vec3(-2, -6, 0.0));
	ball.transform.SetRot(glm::vec3(0, (counter * 5), 0.0));
	ball.transform.SetScale(glm::vec3(0.07, 0.07, 0.07));
}



void MainGame::KeyInput() {

	const Uint8* state = SDL_GetKeyboardState(NULL);
	clubController.HandleInput(state[SDL_SCANCODE_SPACE]); // pass the action of the spacebar to the club controller

}
/*if (currentShader >= shaders.size())
			{
				currentShader = 0;
			}*/
void MainGame::Update()
{

	objTransform();
	clubController.Update(club.transform); //Conect Club class to club transform
	KeyInput();
	DetectBallHit();
	counter = counter + 0.01f;
}

void MainGame::DetectBallHit() {

	//Simple hit detection based on distance between club and ball, can be improved with more complex collision detection if needed

	if (clubController.swingState == SwingState::FORWARD){
		float dist = glm::distance(*club.transform.GetPos(), *ball.transform.GetPos());

	if (dist < 1.0f) { // If the club is close enough to the ball, we consider it a hit

		glm::vec3 launchDist = BallLaunch(club); // Call the function to launch the ball

		//ball apply impulse

	}
}

}

vec3 MainGame::BallLaunch(GameObject& obj) {

	std::cout << "Ball Hit!" << std::endl;

	return glm::vec3(0,0,0);
}

void MainGame::linkBumpMapping(const GameObject& obj)
{
    GLuint diffuseLoc = glGetUniformLocation(bumpShader->ID(), "diffuse");
	GLuint normalLoc = glGetUniformLocation(bumpShader->ID(), "diffuse2");


	//set textures
	glActiveTexture(GL_TEXTURE0);
	obj.diffuse->Bind(0);
	glUniform1i(diffuseLoc, 0);   // diffuse = texture unit 0


	glActiveTexture(GL_TEXTURE1);
	obj.normalMap->Bind(1);
	glUniform1i(normalLoc, 1);    

}

void MainGame::linkADS(const GameObject& obj) {
	
	glm::vec3 lightPos(0.0f, 5.0f, -4.0f); // above and just in front of camera
	glm::vec3 lightColor(1.0f, 1.0f, 1.0f);
	

	obj.shader->setVec3("lightPos", lightPos);
	obj.shader->setVec3("lightColour", lightColor);
	obj.shader->setInt("diffuseTexture", 0);

	obj.shader->setMat4("model", obj.transform.GetModel());
}

void MainGame::drawGame() //FIX THIS SCRIPT
{
	
	_gameDisplay.clearDisplay(0.2f, 0.4f, 0.9f, 1.0f);


	//glDrawArrays(GL_TRIANGLES, 0, 6);
	DrawObjects(ground);
	DrawObjects(ball);
	DrawObjects(club);
	
	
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
	
	if (obj.shader == adsBallShader) {
		linkADS(obj);
	}

	if (obj.shader == adsIronShader) {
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


