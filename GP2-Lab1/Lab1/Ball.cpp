#include "Ball.h"
#include <iostream>


void Ball::ApplyImapct(const glm::vec3& launchdist)
{
	velocity += launchdist;
	std::cout << "velocity: " << velocity.x << ", " << velocity.y << ", " << velocity.z << std::endl;
}

void Ball::Update(Transform& transform, float deltaTime)
{
	velocity.y += gravity * deltaTime; //apply gravity to velocity
	
	glm::vec3 pos = *transform.GetPos(); //get current y position of ball

	pos += velocity * deltaTime; //move ball

	if (pos.y <= BALL_POS) {
		
		pos.y = BALL_POS; //simple ground collision

		if (velocity.y < 0.0f) //if on ground, apply friction to x, y coords
			velocity.y = 0.0f;

		// Rolling friction
		velocity.x *= drag;
		velocity.z *= drag;

		if (velocity.x, velocity.y, velocity.z = 0.0f) {

			isStopped();
		}	
	
	}


	transform.SetPos(pos); //update ball position

	std::cout << "Ball pos: " << pos.x << ", " << pos.y << ", " << pos.z << std::endl;
}

bool Ball::isStopped() {

	return glm::length(velocity) < 0.01f;
}

void Ball::ResetBall(Transform& transform) {

		transform.SetPos(glm::vec3(-2,-6,0));
		velocity = glm::vec3(0.0f);

	
}