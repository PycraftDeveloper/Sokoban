#pragma once

#include <glad/glad.h>

class Shader;

class Color {
private:
	float r, g, b;
	float dr, dg, db;

public:
	Color();

	void Get(float* out);
};

class BackgroundEffect {
private:
	Color* ColoredPoints[4];
	Shader* ShaderInstance = nullptr;
	GLuint vao, vbo, ibo;

public:
	BackgroundEffect();
	~BackgroundEffect();

	void Render();
};