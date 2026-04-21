#pragma once
#include <glm/glm.hpp>
#include "Transform.h"
#include "Macros.h"

class Ball
{
public:
	glm::vec3 velocity = glm::vec3(0.0f);
	float gravity = -9.8f;
	float drag = 1.7f;

	void ApplyImapct(const glm::vec3& impact);

	void Update(Transform& transform, float deltaTime);
	
	void ResetBall(Transform& transform);

	
private:


};

