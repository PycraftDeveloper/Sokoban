#pragma once

#include <iostream>
#include <vector>

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "Shader.hpp"
#include "GeometryUtils.hpp"
#include "Registry.hpp"
#include "Constants.hpp"

class FireworkSparkParticle {
protected:
	float Center[2];
	float Color[4];

	size_t VertexBufferSize;

	GLuint vbo, vao;

	float Radius;

	bool GeometryChanged = true;
	bool ColorChanged = true;

public:
	FireworkSparkParticle() {
		glGenVertexArrays(1, &vao);
		glGenBuffers(1, &vbo);
	}

	~FireworkSparkParticle() {
		if (glIsBuffer(vbo)) {
			glDeleteBuffers(1, &vbo);
		}

		if (glIsVertexArray(vao)) {
			glDeleteVertexArrays(1, &vao);
		}
	}

	inline void SetRadius(float newRadius) {
		if (newRadius == Radius) {
			return;
		}
		Radius = newRadius;
		GeometryChanged = true;
	}

	inline void SetCenter(float* newCenter) {
		if (newCenter[0] == Center[0] && newCenter[1] == Center[1]) {
			return;
		}
		Center[0] = newCenter[0];
		Center[1] = newCenter[1];
		GeometryChanged = true;
	}

	inline void SetColor(float* newColor) {
		if (Color[0] == newColor[0] && Color[1] == newColor[1] && Color[2] == newColor[2] && Color[3] == newColor[3]) {
			return;
		}

		Color[0] = newColor[0];
		Color[1] = newColor[1];
		Color[2] = newColor[2];
		Color[3] = newColor[3];
		ColorChanged = true;
	}

	void Render(glm::mat4 TransformMatrix);
};