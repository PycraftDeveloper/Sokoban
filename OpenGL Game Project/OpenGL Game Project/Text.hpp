#pragma once

#include <iostream>
#include <vector>
#include <string>

#include <glad/glad.h>

#include "Shader.hpp"
#include "GeometryUtils.hpp"
#include "Registry.hpp"
#include "Font.hpp"

class Text {
private:
	std::string Font;
	std::string TextContent;

	size_t GlyphSize;

	FontAtlas* Atlas = nullptr;

	unsigned int FontSize;
	float StartPosition[2];
	float ForegroundColor[4];
	float RenderedBounds[2];

	GLuint QuadVAO, QuadVBO, InstanceVBO, QuadIBO;

	float Rotation = 0;

	bool Changed = true;
	bool FontSet = false;
	bool TextSet = false;
	bool FontSizeSet = false;

public:
	Text() {
		float quadVertices[] = {
			// positions   // texcoord
			0.0f, 1.0f,    0.0f, 1.0f, // 0
			1.0f, 0.0f,    1.0f, 0.0f, // 1
			0.0f, 0.0f,    0.0f, 0.0f, // 2
			1.0f, 1.0f,    1.0f, 1.0f, // 3
		};

		unsigned int quadIndices[] = {
			0, 1, 2,
			0, 3, 1
		};

		glGenVertexArrays(1, &QuadVAO);
		glGenBuffers(1, &QuadVBO);
		glGenBuffers(1, &QuadIBO);
		glBindVertexArray(QuadVAO);

		glBindBuffer(GL_ARRAY_BUFFER, QuadVBO);
		glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), quadVertices, GL_STATIC_DRAW);

		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, QuadIBO);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(quadIndices), quadIndices, GL_STATIC_DRAW);

		glEnableVertexAttribArray(0); // pos
		glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
		glEnableVertexAttribArray(1); // uv
		glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));

		glGenBuffers(1, &InstanceVBO);
		glBindBuffer(GL_ARRAY_BUFFER, InstanceVBO);

		int attrIndex = 2;

		// glyphPos (vec2)
		glEnableVertexAttribArray(attrIndex);
		glVertexAttribPointer(
			attrIndex,                          // Attribute index
			2,                                  // Number of components (vec2)
			GL_FLOAT,                           // Type
			GL_FALSE,                           // Normalized
			sizeof(GlyphInstance),             // Stride (size of one instance)
			(void*)offsetof(GlyphInstance, xPos) // Offset to 'pos' in struct
		);
		glVertexAttribDivisor(attrIndex, 1);
		++attrIndex;

		// glyphSize (vec2)
		glEnableVertexAttribArray(attrIndex);
		glVertexAttribPointer(
			attrIndex,
			2,
			GL_FLOAT,
			GL_FALSE,
			sizeof(GlyphInstance),
			(void*)offsetof(GlyphInstance, xScale)
		);
		glVertexAttribDivisor(attrIndex, 1);
		++attrIndex;

		// uvOrigin (vec2)
		glEnableVertexAttribArray(attrIndex);
		glVertexAttribPointer(
			attrIndex,
			2,
			GL_FLOAT,
			GL_FALSE,
			sizeof(GlyphInstance),
			(void*)offsetof(GlyphInstance, uOrigin)
		);
		glVertexAttribDivisor(attrIndex, 1);
		++attrIndex;

		// uvSize (vec2)
		glEnableVertexAttribArray(attrIndex);
		glVertexAttribPointer(
			attrIndex,
			2,
			GL_FLOAT,
			GL_FALSE,
			sizeof(GlyphInstance),
			(void*)offsetof(GlyphInstance, uSize)
		);
		glVertexAttribDivisor(attrIndex, 1);
		++attrIndex;

		// glyphForegroundColor (vec4)
		glEnableVertexAttribArray(attrIndex);
		glVertexAttribPointer(
			attrIndex,
			4, // vec4 has 4 components
			GL_FLOAT,
			GL_FALSE,
			sizeof(GlyphInstance),
			(void*)offsetof(GlyphInstance, rForegroundColor)
		);
		glVertexAttribDivisor(attrIndex, 1);
		++attrIndex;

		glBindVertexArray(0);
	}

	~Text() {
		if (glIsBuffer(InstanceVBO)) {
			glDeleteBuffers(1, &InstanceVBO);
		}

		if (glIsBuffer(QuadVBO)) {
			glDeleteBuffers(1, &QuadVBO);
		}

		if (glIsVertexArray(QuadVAO)) {
			glDeleteVertexArrays(1, &QuadVAO);
		}
	}

	inline void SetFontSize(unsigned int newFontSize) {
		if (newFontSize == FontSize) {
			return;
		}

		FontSize = newFontSize;
		Changed = true;
		FontSizeSet = true;
	}

	inline void SetForegroundColor(float* newForegroundColor) {
		if (newForegroundColor[0] == ForegroundColor[0] &&
			newForegroundColor[1] == ForegroundColor[1] &&
			newForegroundColor[2] == ForegroundColor[2] &&
			newForegroundColor[3] == ForegroundColor[3]) {
			return;
		}

		ForegroundColor[0] = newForegroundColor[0];
		ForegroundColor[1] = newForegroundColor[1];
		ForegroundColor[2] = newForegroundColor[2];
		ForegroundColor[3] = newForegroundColor[3];
		Changed = true;
	}

	inline void SetFont(std::string newFont) {
		if (newFont == Font) {
			return;
		}

		Font = newFont;
		FontSet = true;
		Changed = true;
	}

	inline void SetText(std::string newText) {
		if (newText == TextContent) {
			return;
		}

		TextContent = newText;
		TextSet = true;
		Changed = true;
	}

	inline void SetStartPosition(float* newStartPosition) {
		if (newStartPosition[0] == StartPosition[0] && newStartPosition[1] == StartPosition[1]) {
			return;
		}

		StartPosition[0] = newStartPosition[0];
		StartPosition[1] = newStartPosition[1];
		Changed = true;
	}

	inline void GetRenderedBounds(float* Out) {
		Out[0] = RenderedBounds[0];
		Out[1] = RenderedBounds[1];
	}

	inline float Get_X_Position() {
		return StartPosition[0];
	}

	inline float Get_Y_Position() {
		return StartPosition[1];
	}

	bool Render();
};