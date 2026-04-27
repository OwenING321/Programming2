#pragma once

#include <glm/glm.hpp>
#include <glm/gtx/transform.hpp>


struct Camera {
	

public:
	Camera() {


	}
	void initCamera(const glm::vec3& pos, float fov, float aspect, float nearClip, float farClip) {

		this->pos = pos;
		this->forward = glm::vec3(0.0f, 0.0f, 1.0f);
		this->up = glm::vec3(0.0f, 1.0f, 0.0f);
		this->projection = glm::perspective(fov, aspect, nearClip, farClip);

	}

	glm::vec3 getPos() const {	return pos;	}\
	
	void setPos(const glm::vec3& newPos) {
		pos = newPos;
		}

	void lookAt(const glm::vec3& target) {
		forward = glm::normalize(target - pos);
	}

	void setForward(const glm::vec3& newForward) {
		forward = newForward; //reset camera to be pointing in right direction
	}

	inline glm::mat4 GetViewProjection() const
	{
		return projection * glm::lookAt(pos, pos + forward, up);
	}

	glm::vec3 forward;
private:

	glm::mat4 projection;
	
	glm::vec3 pos;
	glm::vec3 up;


};
