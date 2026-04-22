#pragma once
#include <glm/glm.hpp>
#include "Transform.h"
#include "Macros.h"


class Ball
{
public:
	glm::vec3 velocity = glm::vec3(0.0f);

	float gravity = -30.0f; //tweaked gravity for better feel

	float drag = 0.950f; //ground roll

	void ApplyImapct(const glm::vec3& impact);

	void Update(Transform& transform, float deltaTime);
	
	void ResetBall(Transform& transform);

	bool isStopped();
	
};

