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


	void run();

private:

	void initSystems();
	void processInput();
	void initShaders();
	void initTextures();
	void gameLoop();
	void drawGame();
	void DrawObjects(const GameObject& obj);
	void DetectBallHit();

	vec3 BallLaunch(Club& club);
	void Update();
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

	Club clubController; 
	Ball ballController;

	Mesh* groundMesh;
	Texture* groundTexture;
	Mesh* ballMesh;
	Texture* ballTexture;
	Mesh clubMesh;
	Texture* clubTexture;
	Texture* clubDiffuse;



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
	Texture* bumpTexture;
	Texture* bumpMapping;

	Mesh* quadMesh;

	Mesh newMesh;
	Camera myCamera;
	

	float counter = 0.0f;
};
 
