#include "MainGame.h"
#include <iostream>
#include <string>
#include "Macros.h"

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
	

	

	//camera pos gets overwritten in update

	myCamera.initCamera(glm::vec3(0, 2, -20), 70.0f, (float)_gameDisplay.getWidth() / _gameDisplay.getHeight(), 0.01f, 1000.0f);



	counter = 0.0f;

	objTransform();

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

	ground.transform.SetPos(glm::vec3(0, -6.1, 0));
	ground.transform.SetRot(glm::vec3(0, 0, 0));
	ground.transform.SetScale(glm::vec3(5, 0, 5));


	//Set club transform

	club.transform.SetPos(glm::vec3(3 ,0, 0.0));
	club.transform.SetRot(glm::vec3(0 ,0, 0));
	club.transform.SetScale(glm::vec3(0.2, 0.2, 0.2));


	//Set ball transform

	ball.transform.SetPos(glm::vec3(-2, -6, 0.0));	
	ball.transform.SetScale(glm::vec3(0.07, 0.07, 0.07));
}



void MainGame::KeyInput() {

	const Uint8* state = SDL_GetKeyboardState(NULL);
	clubController.HandleInput(state[SDL_SCANCODE_SPACE]); // pass the action of the spacebar to the club controller

	if ((state[SDL_SCANCODE_R])) {

		ResetGame();
		

	}

	if ((state[SDL_SCANCODE_RETURN])) {

		if (ballController.isStopped() && ballLaunched)
		NextHit();
		
	}

}

void MainGame::ResetGame() {


	ballController.ResetBall(ball.transform);
	ballLaunched = false;
	myCamera.setPos(camPos);
	myCamera.setForward(glm::vec3(0, 0, 1)); // Reset camera forward direction

}

void MainGame::NextHit() {

	ballLaunched = false;

	myCamera.setPos(camPos);
	myCamera.setForward(glm::vec3(0, 0, 1)); // Reset camera forward direction

	
}
/*if (currentShader >= shaders.size())
			{
				currentShader = 0;
			}*/
void MainGame::Update()
{

	
	clubController.Update(club.transform); //Conect Club class to club transform
	ballController.Update(ball.transform, 0.01f); //Connect Ball class to ball transform

	if (ballLaunched) {

		UpdateCamera();
	}
	
	KeyInput();
	DetectBallHit();
	counter = counter + 0.01f;
}

void MainGame::UpdateCamera() {

	glm::vec3 ballPos = ball.transform.GetModel() * glm::vec4(0, 0, 0, 1);

	glm::vec3 newCamPos = ballPos * BALL_CAM_OFFSET_MULTIPLYER + camPos;


	myCamera.setForward(glm::vec3(0,0,1)); // Make camera look at ball

	myCamera.lookAt(ballPos); // Make camera look at ball
	myCamera.setPos(newCamPos); // Set camera position based on ball position with an offset


}

void MainGame::DetectBallHit() {

	//Simple hit detection based on distance between club and ball, can be improved with more complex collision detection if needed
	

	if (clubController.swingState == SwingState::FORWARD){

		glm::vec3 clubFacePos = club.transform.GetModel() * glm::vec4(-24, -26.5, 0, 1); // Approximate position of the club face in model space
		glm::vec3 ballPos = ball.transform.GetModel() * glm::vec4(0,0,0,1);

		std::cout << clubFacePos.y << " = club pos" << std::endl;

		
		float dist = glm::distance(clubFacePos, ballPos);

		
	if (dist < 1.0f) { // If the club is close enough to the ball, we consider it a hit

		std::cout << "Hit Detected! Distance: " << dist << std::endl;

		glm::vec3 launchDist = BallLaunch(clubController); // Call the function to launch the ball

		ballController.ApplyImapct(launchDist);
		//ball apply impulse

	}

	
}

}

vec3 MainGame::BallLaunch(Club& club) {

	
	
	float angle = glm::radians(club.loftAngle); // Get the current x rotation of the club, which represents how far back it was swung

	glm::vec3 dir;
	dir.x = glm::radians(((float)rand() / RAND_MAX) * (40.0f - 30.0f));
	dir.y = sin(angle);
	dir.z = cos(angle);

	dir = normalize(dir); // Normalize the direction vector

	float power = (club.forwardSpeed * (club.pulledBackX / club.max_backSwing_rot_x) * 13); //POWER_SCALE;

	std::cout << "power level:" << " + " << power << std::endl;

	ballLaunched = true;

	return power * dir;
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


