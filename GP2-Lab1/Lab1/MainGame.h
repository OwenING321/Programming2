#pragma once
#include <SDL\SDL.h>
#include <GL/glew.h>
#include <glm/glm.hpp>
#include "Display.h" 
#include "Shader.h"
#include "Mesh.h"
#include "Texture.h"
#include "transform.h"
#include "Camera.h"
#include "GameObject.h"
#include "Club.h"
#include "Ball.h"
#include "Macros.h"

using namespace glm;

enum class GameState{PLAY, EXIT};

class MainGame
{
public:
	MainGame();
	~MainGame();

	void objTransform();

	//Helpers
	GameObject& GetActiveClub() { return usingDriver ? driver : club; }
	vec3 GetBallPos() { return ball.transform.GetModel() * vec4(0, 0, 0, 1); }
	vec3 GetClubPos() { return GetActiveClub().transform.GetModel() * vec4(0, 0, 0, 1); }
	


	void run();

	bool ballLaunched = false;
private:


	void initSystems();
	void initObjects();
	void processInput();
	void initShaders();
	void initTextures();
	void ClubCam();
	void gameLoop();
	void drawGame();
	void DrawObjects(const GameObject& obj);
	void DetectGoal();

	void DetectBallHit();
	void BallCam();
	void initTrees();
	void initGreens();

	vec3 BallLaunch(Club& club);
	
	void Update();
	void UpdateCamera();
	void ResetGame();
	void NextHit();
	vec3 RealignClub();

	void linkBumpMapping(const GameObject& obj);
	void linkADS(const GameObject& obj);
	void KeyInput();

	

	Display _gameDisplay;
	GameState _gameState;
	Mesh* monkeyMesh;


	GameObject ground;
	GameObject ball;
	GameObject club;
	GameObject driver;

	

	std::vector<GameObject> tree_Bark;
	std::vector<GameObject> tree_Leaves;
	std::vector<GameObject> golfGreen;
	std::vector<GameObject> golfFlag;
	std::vector<GameObject> winCondition;

	Club clubController; 
	Ball ballController;

	Mesh* groundMesh;
	Mesh* ballMesh;
	Mesh* clubMesh;
	Mesh* treeBarkMesh;
	Mesh* treeLeafMesh;
	Mesh* bumpMesh;
	Mesh* quadMesh;
	Mesh* golfGreenMesh;
	Mesh* flagMesh;
	Mesh* winConMesh;

	Mesh newMesh;

	Shader* shader; 
	Shader* rimShader;
	Shader* fogShader;
	Shader* toonShader;
	Shader* bumpShader;
	Shader* adsShader;
	Shader* adsGroundShader;
	Shader* adsBallShader;
	Shader* adsIronShader;
	Shader* adsTreeShader;
	Shader* adsGolfGreenShader;
	Shader* adsFlagShader;

	Texture* clubTexture;
	Texture* clubDiffuse;
	Texture* ballTexture;
	Texture* groundTexture;
	Texture* texture;
	Texture* golfBallTexture;
	Texture* golfBallDiffuse;
	Texture* bumpTexture;
	Texture* bumpMapping;
	Texture* barkTexture;
	Texture* leafTexture;
	Texture* treeBumpTexture;


	Camera myCamera;
	

	float counter = 0.0f;
	bool ballCam = true;
	bool previousCameraState = false;
	bool usingDriver = false;
	bool previousClubState = false;
	bool forcedResetPos = true;
	int currentHole = 0;

	glm::vec3 camPos = glm::vec3(0, 8, -20);
};
 
