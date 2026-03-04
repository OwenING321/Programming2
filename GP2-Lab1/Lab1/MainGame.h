#pragma once
#include <SDL\SDL.h>
#include <GL/glew.h>
#include "Display.h" 
#include "Shader.h"
#include "Mesh.h"
#include "Texture.h"
#include "transform.h"
#include "Camera.h"

enum class GameState{PLAY, EXIT};

class MainGame
{
public:
	MainGame();
	~MainGame();

	void run();

private:

	void initSystems();
	void processInput();
	void gameLoop();
	void drawGame();
	void Update();

	Display _gameDisplay;
	GameState _gameState;
	Mesh* mesh;
	Shader* shader; 
	Shader* rimShader;
	Shader* fogShader;
	Shader* toonShader;
	Texture* texture;


	Mesh newMesh;
	Camera myCamera;
	

	float counter = 0.0f;
};

