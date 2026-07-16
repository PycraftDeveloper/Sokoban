#include "Texture.hpp"

#include "STB/stb_image.h"

void Texture::LoadTexture(std::string TextureFilePath) {
	int TextureSize[2];
	int Channels;

	unsigned char* data = stbi_load(
		TextureFilePath.c_str(),
		&TextureSize[0], &TextureSize[1],
		&Channels, 0);

	if (!data) {
		std::cout << "Could not load texture!" << std::endl;
		throw std::runtime_error("Could not load texture!");
	}

	glBindTexture(GL_TEXTURE_2D, Tex);

	glTexImage2D(
		GL_TEXTURE_2D, 0, GL_RGBA,
		TextureSize[0], TextureSize[1], 0, GL_RGBA,
		GL_UNSIGNED_BYTE, data);

	glGenerateMipmap(GL_TEXTURE_2D);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_POINT); // Want to be pixel-art ish
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_POINT); // Want to be pixel-art ish

	stbi_image_free(data);
}