#pragma once

#include <iostream>
#include <vector>

#include <glad/glad.h>

#include "Shader.hpp"
#include "GeometryUtils.hpp"
#include "Registry.hpp"

class RectangleShape {
private:
	float Size[2];
	float Center[2];
	float Color[4];
	size_t VertexBufferSize;
	unsigned int CornerRadius;
	unsigned int Width;

	GLuint vbo, vao;
	Shader* ShaderInstance = nullptr;

	float Rotation = 0;

	bool GeometryChanged = true;
	bool ColorChanged = true;

public:
	RectangleShape() {
		glGenVertexArrays(1, &vao);
		glGenBuffers(1, &vbo);
	}

	~RectangleShape() {
		if (glIsBuffer(vbo)) {
			glDeleteBuffers(1, &vbo);
		}

		if (glIsVertexArray(vao)) {
			glDeleteVertexArrays(1, &vao);
		}
	}

	inline void SetSize(float* newSize) {
		if (newSize[0] == Size[0] && newSize[1] == Size[1]) {
			return;
		}

		Size[0] = newSize[0];
		Size[1] = newSize[1];
		GeometryChanged = true;
	}

	inline void SetWidth(unsigned int newWidth) {
		if (newWidth == Width) {
			return;
		}

		Width = newWidth;
		GeometryChanged = true;
	}

	inline void SetCornerRadius(unsigned int newCornerRadius) {
		if (newCornerRadius == CornerRadius) {
			return;
		}

		CornerRadius = newCornerRadius;
		GeometryChanged = true;
	}

	inline void SetColor(float* newColor) {
		if (newColor[0] == Color[0] && newColor[1] == Color[1] && newColor[2] == Color[2] && newColor[3] == Color[3]) {
			return;
		}

		Color[0] = newColor[0];
		Color[1] = newColor[1];
		Color[2] = newColor[2];
		Color[3] = newColor[3];
		ColorChanged = true;
	}

	inline void SetCenter(float* newCenter) {
		if (newCenter[0] == Center[0] && newCenter[1] == Center[1]) {
			return;
		}
		Center[0] = newCenter[0];
		Center[1] = newCenter[1];
		GeometryChanged = true;
	}

	void Render();
};