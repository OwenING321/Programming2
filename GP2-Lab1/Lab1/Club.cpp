#include "Club.h"
#include <iostream>


void Club::Update(Transform& clubTransform, const glm::vec3& ballPos)
{
        	
	

	switch (swingState) {
	case SwingState::BACK:
		SwingBack(clubTransform);
		break;
	case SwingState::FORWARD:
		SwingForward(clubTransform);
		break;
	case SwingState::IDLE:
		SwingIdle(clubTransform);
		break;
	}

	
}

void Club::SwingBack(Transform& clubTransform) {

	currentX += pullBackSpeed * deltaTime; // Increase currentX based on pullBackSpeed and deltaTime
	

	if (currentX >= max_backSwing_rot_x) {
		currentX = max_backSwing_rot_x; // Clamp the x rotation to the max x rotation
	}

	pulledBackX = currentX; // Store the pulled back x rotation 

	
	clubTransform.SetRot(glm::vec3(currentX, rotation, 0)); // Set the club's rotation based on currentX and currentZ
}

void Club::SwingForward(Transform& clubTransform) {

	currentX -= forwardSpeed * deltaTime; //Decrease currentX based on forwardSpeed and deltaTime
	

	if (currentX <= -pulledBackX) //Stop swinging when we reach the mirrored version of the max swing
	
	{
		
		swingState = SwingState::IDLE; // Set swing state back to idle
	}

	clubTransform.SetRot(glm::vec3(currentX, rotation, 0));
}
	
void Club::SwingIdle(Transform& clubTransform) {
	

	if (currentX <= 0 ) {
		currentX += postSwingSpeed * deltaTime; 
		
	}
	else if (currentX >= 0) {
		currentX -= postSwingSpeed * deltaTime;
		
	}
	clubTransform.SetRot(glm::vec3(currentX, rotation, 0));
	
	
}

void Club::HandleInput(bool spaceDown) {
	

	if (spaceDown) {
		if ( swingState == SwingState::IDLE) {
			swingState = SwingState::BACK; //if spacebar is pressed and club is idle, start swinging back
		}
	}
	else {
		if (swingState == SwingState::BACK) {
			swingState = SwingState::FORWARD; //if spacebar is released and club is swinging back, start swinging forward

			spaceDown = false; //reset spaceDown to prevent multiple swings
		}
	}
}


void Club::RotateLeft(float amount) {
	
	rotation += amount * deltaTime;

}

void Club::RotateRight(float amount) {

	rotation -= amount * deltaTime;

}
void Club::SetClubType(bool usingDriver){

	if (!usingDriver) {
		float max_backSwing_rot_x = 2.5f; // Maximum rotation angle for swinging back x 
		float forwardSpeed = 5.0f; // Speed of swinging forward in degrees per second
		float pulledBackX = 0.0f; // used to store the x rotation back swing so that it can be mirrored for the forward swing
		float loftAngle = 30.0f;

	}
	if (usingDriver) {

		float max_backSwing_rot_x = 4.0f; // Maximum rotation angle for swinging back x 
		float forwardSpeed = 8.0f; // Speed of swinging forward in degrees per second
		float pulledBackX = 0.0f; // used to store the x rotation back swing so that it can be mirrored for the forward swing
		float loftAngle = 15.0f;

	}


}

