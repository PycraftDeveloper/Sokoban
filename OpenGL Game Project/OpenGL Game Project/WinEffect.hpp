#pragma once

#include <vector>

#include <glad/glad.h>

class FireworkEffect;
class Shader;
class Text;

class WinEffect { // Firework effect!
private:
	Text* YouWinText;

	std::vector<FireworkEffect*> ParticleSystems;

	float Duration = 15.0f;
	float SpawnInterval = 0.0f;

	Shader* OverlayShaderInstance = nullptr;
	Shader* TintShaderInstance = nullptr;
	GLuint fbo[2], texture[2];

	GLuint vao, vbo, ibo;
	int current_fbo = 0;

	float TintStrength = 0.0f;

public:
	WinEffect();

	~WinEffect();

	bool Render();
};