#pragma once
#include <SDL\SDL.h>
#include <GL/glew.h>
#include "Transform.h"
#include <glm/detail/type_vec.hpp>

enum class SwingState { BACK, FORWARD, IDLE };

class Club
{
public:

	SwingState swingState = SwingState::IDLE;

	void Update(Transform& clubTransform, const glm::vec3& ballPos);


	void SwingBack(Transform& clubTransform);
	void SwingForward(Transform& clubTransform);
	void SwingIdle(Transform& clubTransform);
	void HandleInput(bool spaceDown);

	void RotateLeft(float amount);
	void RotateRight(float amount);

	float const GetXRot() { return currentX; }
	
	void SetClubType(bool usingDriver);

	float max_backSwing_rot_x = 2.5f; // Maximum rotation angle for swinging back x 
	float forwardSpeed = 5.0f; // Speed of swinging forward in degrees per second
	float pulledBackX = 0.0f; // used to store the x rotation back swing so that it can be mirrored for the forward swing
	float loftAngle = 30.0f;

	float rotation = 0.0f;

	float currentX = 0.0f; // Current rotation angle around x-axis
	float cameraAngle = 0.0f; // Angle for camera rotation around the ball

private:

	

	float deltaTime = 0.016f;


	float pullBackSpeed = 1.0f; // Speed of swinging back in degrees per second
	
	float postSwingSpeed = 0.750f; // Speed of returning to idle position after swing in degrees per second

};
