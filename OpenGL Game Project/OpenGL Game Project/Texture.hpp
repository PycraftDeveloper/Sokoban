#pragma once

#include <string>
#include <iostream>

#include <glad/glad.h>

class Texture {
private:
	GLuint Tex;

public:
	Texture() {
		glGenTextures(1, &Tex);
	}

	~Texture() {
		if (glIsTexture(Tex)) {
			glDeleteTextures(1, &Tex);
		}
	}

	void LoadTexture(std::string TextureFilePath);

	inline GLuint Use() {
		return Tex;
	}
};