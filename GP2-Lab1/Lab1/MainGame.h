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
	vec3 GetBallPos() { return ball.transform.GetModel() * vec4(0, 0, 0, 1); }
	vec3 GetClubPos() { return club.transform.GetModel() * vec4(0, 0, 0, 1); }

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
	void DetectBallHit();
	void BallCam();
	void initTrees();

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
	std::vector<GameObject> trees;

	Club clubController; 
	Ball ballController;

	Mesh* groundMesh;
	Texture* groundTexture;
	Mesh* ballMesh;
	Texture* ballTexture;
	Mesh* clubMesh;
	Texture* clubTexture;
	Texture* clubDiffuse;
	Mesh* treeMesh;



	Mesh* bumpMesh;
	Shader* shader; 
	Shader* rimShader;
	Shader* fogShader;
	Shader* toonShader;
	Shader* bumpShader;
	Shader* adsShader;
	Shader* adsGroundShader;
	Shader* adsBallShader;
	Shader* adsIronShader;

	Texture* texture;
	Texture* golfBallTexture;
	Texture* golfBallDiffuse;
	Texture* bumpTexture;
	Texture* bumpMapping;
	Texture* treeTexture;
	Texture* treeBumpTexture;

	Mesh* quadMesh;

	Mesh newMesh;
	Camera myCamera;
	

	float counter = 0.0f;
	bool ballCam = true;
	bool previousCKeyState = false;
	glm::vec3 camPos = glm::vec3(0, 2, -20);
};
 
