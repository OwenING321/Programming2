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


	initObjects();


	//camera pos gets overwritten in update

	myCamera.initCamera(glm::vec3(0, 2, -20), 70.0f, (float)_gameDisplay.getWidth() / _gameDisplay.getHeight(), 0.1f, 1000.0f);



	counter = 0.0f;

	objTransform();

}


void MainGame::initObjects()
{
	//GROUND OBJECT
	ground.mesh = new Mesh();
	ground.mesh->loadModel("..\\res\\ground.obj"); //load model
	ground.shader = adsGroundShader; //load shader
	ground.normalMap = bumpMapping; 
	ground.diffuse = bumpTexture; 

	//Ball OBJECT
	ball.mesh = new Mesh();
	ball.mesh->loadModel("..\\res\\golf_ball.obj"); //load model
	ball.shader = adsBallShader; //load shader
	ball.normalMap = golfBallTexture; //GET BALL DIFFUSE
	ball.diffuse = golfBallTexture; //GET BALL TEXTURE

	//Club OBJECT
	club.mesh = new Mesh();
	club.mesh->loadModel("..\\res\\iron.obj"); //load model
	club.shader = adsIronShader;
	club.diffuse = clubDiffuse;
	club.texture = clubTexture;


	//Driver Object

	driver.mesh = new Mesh();
	driver.mesh->loadModel("..\\res\\driver.obj"); //load model
	driver.shader = adsIronShader;
	driver.diffuse = clubDiffuse;
	driver.texture = clubTexture;

	//Green OBJECT

	golfGreenMesh = new Mesh();
	golfGreenMesh->loadModel("..\\res\\greenGround.obj"); //load model
	

	//Flag OBJECT
	
	flagMesh = new Mesh();
	flagMesh->loadModel("..\\res\\Flag.obj");

	//Win Condition

	winConMesh = new Mesh();
	winConMesh->loadModel("..\\res\\Circle.obj");
	
	initGreens();

	//Tree Object

	treeBarkMesh = new Mesh();
	treeBarkMesh->loadModel("..\\res\\Tree_Bark.obj"); //load inital model once

	treeLeafMesh = new Mesh();
	treeLeafMesh->loadModel("..\\res\\Tree_Leaves.obj"); //load inital model once


	initTrees(); // Initialize tree positions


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

	adsTreeShader = new Shader();
	adsTreeShader->init("..\\res\\adsTree.vert", "..\\res\\adsTree.frag");

	adsGolfGreenShader = new Shader();
	adsGolfGreenShader->init("..\\res\\adsGreen.vert", "..\\res\\adsGreen.frag");

	adsFlagShader = new Shader();
	adsFlagShader->init("..\\res\\adsFlag.vert", "..\\res\\adsFlag.frag");


	shaders.push_back(adsShader);
	shaders.push_back(rimShader);
	shaders.push_back(fogShader);
	shaders.push_back(toonShader);
	shaders.push_back(bumpShader);
	shaders.push_back(adsBallShader);
	shaders.push_back(adsGroundShader);
	shaders.push_back(adsIronShader);
	shaders.push_back(adsTreeShader);
	shaders.push_back(adsGolfGreenShader);
	shaders.push_back(adsFlagShader);

}

void MainGame::initTextures()
{

	texture = new Texture("..\\res\\bricks.jpg"); //load texture
	bumpMapping = new Texture("..\\res\\n.jpg");
	bumpTexture = new Texture("..\\res\\grass.jpg");
	clubDiffuse = new Texture("..\\res\\golf_diffuse.jpg");
	clubTexture = new Texture("..\\res\\golf_Texture.jpg");
	barkTexture = new Texture("..\\res\\bark.jpg");
	leafTexture = new Texture("..\\res\\Leaf_Text.jpg");

	golfBallDiffuse = new Texture("..\\res\\golfBall.jpg");
	golfBallTexture = new Texture("..\\res\\golfBallTexture.jpg"); //CHANGE
}

void MainGame::initGreens() {

	int numOfGreens = 3;
	int spacing = 200;

	for (int i = 0; i < numOfGreens; i++) {

		GameObject green;
		green.mesh = golfGreenMesh;
		green.shader = adsGolfGreenShader;
		green.normalMap = bumpMapping;
		green.diffuse = bumpTexture;
		green.transform.SetPos(glm::vec3(i * spacing - GREEN_X_OFFSET, GROUND, GREEN_Z_OFFSET));
		green.transform.SetScale(glm::vec3(0.3f, 0.0f, 0.3f));

		golfGreen.push_back(green);


		GameObject flag;
		flag.mesh = flagMesh;
		flag.shader = adsFlagShader;
		flag.diffuse = clubDiffuse;
		flag.texture = clubTexture;
		flag.transform.SetPos(glm::vec3(i * spacing - GREEN_X_OFFSET, 0, GREEN_Z_OFFSET));
		flag.transform.SetScale(glm::vec3(0.5f));

		golfFlag.push_back(flag);

		GameObject winCon;
		winCon.mesh = winConMesh;
		winCon.shader = adsFlagShader;
		winCon.texture = clubTexture;
		winCon.diffuse = clubDiffuse;
		winCon.transform.SetPos(glm::vec3(i * spacing - GREEN_X_OFFSET, 0, GREEN_Z_OFFSET));
		winCon.transform.SetScale(glm::vec3(1.0f, 1.0f, 1.0f));

		winCondition.push_back(winCon);
	}


}
void MainGame::initTrees() {

	int treesPerRow = 30;
	int numOfRows = 4;
	float spacing = 40.0f;
	float fairwayWidth = 50.0f;

	for (int i = 0; i < numOfRows; i++) {

		float xPos;

		//each i value is a seperate row

		if (i == 0) {
			xPos = -fairwayWidth; 
		}
		 if (i == 1) {
			 xPos = -fairwayWidth + spacing - ROW_OFFSET2;
		}

		if (i == 2) {
			xPos = fairwayWidth;
		}

		if (i == 3) {
			xPos = fairwayWidth + spacing + ROW_OFFSET;

		}



		for (int j = 0; j < treesPerRow; j++) {

			float treeZpos = (j - treesPerRow / 2) * spacing; // Center trees around the middle of the row (fairway
			float treeXpos = (i - numOfRows / 2)  * spacing; // Space rows apart in the z direction
			
			GameObject treeBarks; //plural cause there are many of them

			treeBarks.mesh = treeBarkMesh;     // reuse same mesh pointer
			treeBarks.shader = adsBallShader;
			treeBarks.diffuse = barkTexture; // reuse same texture pointer
			treeBarks.texture = barkTexture;   // reuse same texture pointer

			glm::vec3 treePos = glm::vec3(xPos + treeXpos, GROUND, -treeZpos);

			treeBarks.transform.SetPos(treePos);
			treeBarks.transform.SetScale(glm::vec3(5.0f));

			tree_Bark.push_back(treeBarks); // store it

			GameObject treeLeaves;

			treeLeaves.mesh = treeLeafMesh;   // reuse same mesh pointer
			treeLeaves.shader = adsTreeShader;
			treeLeaves.diffuse = leafTexture; // reuse same texture pointer
			treeLeaves.texture = leafTexture;   // reuse same texture pointer

			treeLeaves.transform.SetPos(glm::vec3(treePos.x, treePos.y, treePos.z - LEAF_OFFSET));
			treeLeaves.transform.SetScale(glm::vec3(5.0f));

			tree_Leaves.push_back(treeLeaves); // store it
			

			// Store or render the tree object as needed
		}
	}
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

	club.transform.SetPos(glm::vec3(0 ,0, -500));
	club.transform.SetRot(glm::vec3(0 ,0, 0));
	club.transform.SetScale(glm::vec3(0.2, 0.2, 0.2));


	//Set driver transform	

	driver.transform.SetPos(glm::vec3(0, 0, 0));
	driver.transform.SetRot(glm::vec3(0, 0, 0));
	driver.transform.SetScale(glm::vec3(0.2, 0.2, 0.2));


	//Set ball transform

	ball.transform.SetPos(glm::vec3(-2, -6, 0.0));	
	ball.transform.SetScale(glm::vec3(0.07, 0.07, 0.07));


}

void MainGame::Update()
{

	clubController.cameraAngle = clubController.rotation; // Set club camera angle to match club rotation

	
		clubController.Update(GetActiveClub().transform, GetBallPos()); //Conect the specific club to the club controller which gives the ability to swing
	

	if (!ballLaunched) {
		ClubCam();

		if (clubController.swingState == SwingState::IDLE) {

			glm::vec3 ballGluedPos = GetActiveClub().transform.GetModel() * glm::vec4(-24, -26.5, 0, 1); //glued to club face
			ballGluedPos.y = -6; // Keep ball at correct height above ground
			ball.transform.SetPos(ballGluedPos); // Set ball position to be glued to club before launch
			ballController.velocity = glm::vec3(0.0f);
		}

	}



	ballController.Update(ball.transform, 0.01f); //Connect Ball class to ball transform

	if (ballLaunched && ballCam) {

		BallCam();
	}

	KeyInput();
	DetectBallHit();
	counter = counter + 0.01f;


}


void MainGame::KeyInput() {

	const Uint8* state = SDL_GetKeyboardState(NULL);
	clubController.HandleInput(state[SDL_SCANCODE_SPACE]); // pass the action of the spacebar to the club controller

	if ((state[SDL_SCANCODE_R])) {

		ResetGame();
		RealignClub(); // Move club back to be aligned with ball for next hit
		

	}

	if ((state[SDL_SCANCODE_RETURN])) {

		if (ballController.isStopped() && ballLaunched) {

			NextHit();
			RealignClub(); // Move club back to be aligned with ball for next hit

		}
		
		
	}
	
	bool cKeydown = state[SDL_SCANCODE_C];
	if ((cKeydown && !previousCameraState)) {

		ballCam = !ballCam; // Toggle ball camera mode o
		
		if (!ballCam) {
			ClubCam(); // Switch back to club camera when exiting ball camera mode
		}

	previousCameraState = cKeydown; // Update the button pressed state
	}

	if (state[SDL_SCANCODE_D]) {

		clubController.RotateLeft(1.0f);
	
	}
	if (state[SDL_SCANCODE_A]) {

		clubController.RotateRight(1.0f);
		

	}

	bool tabKeyDown = state[SDL_SCANCODE_TAB];

	if (tabKeyDown && !previousClubState) {
		usingDriver = !usingDriver; 
		

		clubController.SetClubType(usingDriver); // Change Loft based on club type

	}
	previousClubState = tabKeyDown;
	



}

void MainGame::ResetGame() {

	

	ballController.ResetBall(ball.transform); // Reset ball position and velocity

	ballLaunched = false;
	myCamera.setPos(camPos);
	myCamera.setForward(glm::vec3(0, 0, 1)); // Reset camera forward direction


}

void MainGame::NextHit() {

	ballLaunched = false;

	myCamera.setPos(GetBallPos() + camPos); // reset camera to be on new ball pos

	myCamera.setForward(glm::vec3(0, 0, 1)); // Reset camera forward direction
	
}

vec3 MainGame::RealignClub() {

	GetBallPos(); // Get current ball position
	GetClubPos(); // Get current club position	

	glm::vec3 clubOffSet = glm::vec3(-4.6, BALL_POS, 0); // Approximate offset from club transform to club face in model space
	
	glm::vec3 setClubPos = GetBallPos() - clubOffSet;

	GetActiveClub().transform.SetPos(setClubPos); // Set club position to be aligned with ball for next hit

	return setClubPos;

}
/*if (currentShader >= shaders.size())
			{
				currentShader = 0;
			}*/


void MainGame::ClubCam() {

	
	
	glm::vec3 clubPos = GetClubPos(); // targetPos

	float rotation = clubController.rotation;
	float camRadius = 20.0f;
	float camHeight = 2.0f;

	glm::vec3 orbit(sin(rotation) * camRadius, camHeight, cos(rotation) * camRadius);
	
	glm::vec3 newCameraPos = clubPos + -orbit; // -orbit to be behind camera
	
	myCamera.setPos(newCameraPos); //Camera follows club rotation

	myCamera.lookAt(clubPos); // Make camera look at club



	
}

void MainGame::BallCam() {

	

	glm::vec3 newCamPos = GetBallPos() + BALL_CAM_OFFSET_MULTIPLYER + camPos; //


	//myCamera.setForward(glm::vec3(0,0,1)); // Make camera look at ball

	myCamera.lookAt(GetBallPos()); // Make camera look at ball
	myCamera.setPos(newCamPos); // Set camera position based on ball position with an offset


}

void MainGame::DetectBallHit() {
	
	if (clubController.swingState == SwingState::FORWARD){

		glm::vec3 clubFacePos = GetActiveClub().transform.GetModel() * glm::vec4(-24, -26.5, 0, 1); // Approximate position of the club face in model space
		 
		
		float dist = glm::distance(clubFacePos, GetBallPos());

		
	if (dist < 1.0f) { // If the club is close enough to the ball, we consider it a hit

		

		glm::vec3 launchDist = BallLaunch(clubController); // Call the function to launch the ball

		ballController.ApplyImapct(launchDist);
		

	}

}

}

void MainGame::DetectGoal() {

	std::cout << "w" << endl;
	//glm::vec3 winPos = *winCondition[currentHole].transform.GetPos();

	//float dist = distance(GetBallPos(), (winPos));

	//if (dist < GOAL_RADIUS) {
	//	
	//}

}

vec3 MainGame::BallLaunch(Club& club) {

	
	
	float loft = glm::radians(club.loftAngle); // Get the current x rotation of the club, which represents how far back it was swung
	float facing = club.rotation;

	glm::vec3 dir;
	dir.x = sin(facing);
	dir.y = sin(loft);
	dir.z = cos(facing);

	dir = normalize(dir); // Normalize the direction vector

	float power;

	if (usingDriver) {

		 power = (club.forwardSpeed * (club.pulledBackX / club.max_backSwing_rot_x) * DRIVER_POWER); //Driver Power

	}
	else if (!usingDriver) 
	{
		power = (club.forwardSpeed * (club.pulledBackX / club.max_backSwing_rot_x) * IRON_POWER); //Iron Power
		
	}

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

void MainGame::drawGame() 
{
	
  _gameDisplay.clearDisplay(0.2f, 0.4f, 0.9f, 1.0f);


	

	DrawObjects(ground);

	for (GameObject& green : golfGreen) {

		DrawObjects(green);
	}

	for (GameObject& treeBark : tree_Bark) {
		DrawObjects(treeBark);
	}
	for (GameObject& treeLeaves : tree_Leaves) {
		DrawObjects(treeLeaves);
	}

	for (GameObject& flag : golfFlag) {

		DrawObjects(flag);
	}
	
	for (GameObject& winCon : winCondition) {

		DrawObjects(winCon);

	}

	DrawObjects(ball);
	DrawObjects(GetActiveClub()); //draw the active club
	



	
	
										//	shaders[currentShader]->Bind();               //saving for later
										//	shaders[currentShader]->Update(transform, myCamera); //saving for later (Maybe golf club shader switch)




	_gameDisplay.swapBuffer();

}

void MainGame::DrawObjects(const GameObject& obj) {


	obj.shader->Bind();
	obj.shader->Update(obj.transform, myCamera);
	
	if (obj.shader == adsBallShader || obj.shader == adsIronShader || obj.shader == adsTreeShader || obj.shader == adsGroundShader || obj.shader == adsGolfGreenShader || obj.shader == adsFlagShader) {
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


