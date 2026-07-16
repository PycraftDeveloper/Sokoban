#include <string>
#include <iostream>

#include <glad/glad.h>
#include <ft2build.h>
#include FT_FREETYPE_H

#include "Font.hpp"

FontAtlas::FontAtlas(const std::string& path, int pixelHeight) {
	const int padding = 2;

	FT_Library ft;
	if (FT_Init_FreeType(&ft)) {
		std::cout << "Could not init FreeType" << std::endl;
		throw std::runtime_error("Could not init FreeType!");
	}

	FT_Face face;
	if (FT_New_Face(ft, path.c_str(), 0, &face)) {
		std::cout << "Failed to load font (check path is correct)" << std::endl;
		throw std::runtime_error("Failed to load font!");
	}

	FT_Set_Pixel_Sizes(face, 0, pixelHeight);
	BaseLine = face->size->metrics.ascender >> 6; // Convert from 26.6 fixed-point format to pixels

	// Preload ASCII 32-126
	int maxWidth = 0, maxHeight = 0;
	for (char c = 32; c < 127; c++) {
		if (FT_Load_Char(face, c, FT_LOAD_RENDER)) {
			continue;
		}
		maxWidth += face->glyph->bitmap.width + padding;
		maxHeight = std::max(maxHeight, (int)face->glyph->bitmap.rows);
	}
	atlasWidth = maxWidth;
	atlasHeight = maxHeight;

	glGenTextures(1, &textureID);
	glBindTexture(GL_TEXTURE_2D, textureID);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, atlasWidth, atlasHeight, 0, GL_RED, GL_UNSIGNED_BYTE, nullptr);

	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

	int xOffset = 0;
	for (char c = 32; c < 127; c++) {
		if (FT_Load_Char(face, c, FT_LOAD_RENDER)) continue;

		glTexSubImage2D(GL_TEXTURE_2D, 0, xOffset, 0, face->glyph->bitmap.width, face->glyph->bitmap.rows,
			GL_RED, GL_UNSIGNED_BYTE, face->glyph->bitmap.buffer);

		Character ch = {
			(float)xOffset / atlasWidth, 0.0f,
			(float)face->glyph->bitmap.width / atlasWidth, (float)face->glyph->bitmap.rows / atlasHeight,
			face->glyph->bitmap.width, face->glyph->bitmap.rows,
			face->glyph->bitmap_left, face->glyph->bitmap_top,
			(unsigned int)face->glyph->advance.x
		};

		characters[c] = ch;
		xOffset += face->glyph->bitmap.width + padding;
	}

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	FT_Done_Face(face);
	FT_Done_FreeType(ft);
}

FontAtlas::~FontAtlas() {
	glDeleteTextures(1, &textureID);
}