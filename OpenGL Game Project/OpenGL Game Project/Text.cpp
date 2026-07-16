#include "Text.hpp"

bool Text::Render() {
	if (!FontSet) {
		std::cout << "Font is not set!" << std::endl;
		throw std::runtime_error("Font not set!");
	}

	if (!TextSet) {
		std::cout << "Text is not set!" << std::endl;
		throw std::runtime_error("Text not set!");
	}

	if (!FontSizeSet) {
		std::cout << "Font size is not set!" << std::endl;
		throw std::runtime_error("Font size not set!");
	}

	bool DidChange = false;

	if (Changed) {
		DidChange = true;
		Changed = false;

		std::vector<GlyphInstance> glyphs;

		float x = StartPosition[0];
		float y = StartPosition[1];

		Atlas = Registry::FontAtlases[{Font, FontSize}];

		if (Atlas == nullptr) {
			Registry::FontAtlases[{Font, FontSize}] = new FontAtlas(Font, FontSize);
			Atlas = Registry::FontAtlases[{Font, FontSize}];
		}

		struct Word {
			std::string word;
			float xSize;
			bool newLine = false;
		};

		Word CurrentWord;

		for (size_t i = 0; i < TextContent.size(); i++) {
			char c = TextContent[i];

			// Detect "/n"
			if (c == '\n') {
				x = StartPosition[0];
				y += FontSize; // Skip the 'n'
				continue;
			}

			if (Atlas->characters.count(c) == 0) {
				continue;
			}

			if (c == ' ') {
				if (CurrentWord.newLine) {
					CurrentWord.newLine = false;
					x = StartPosition[0];
					y += FontSize;
				}

				CurrentWord.word += ' ';

				for (char l : CurrentWord.word) {
					const Character& ch = Atlas->characters[l];
					float xpos = x + ch.xBearing;
					float ypos = y + (Atlas->BaseLine - ch.yBearing);

					glyphs.push_back({
						xpos, ypos,
						static_cast<float>(ch.xSize), static_cast<float>(ch.ySize),
						ch.uOrigin, ch.vOrigin,
						ch.uSize, ch.vSize,
						ForegroundColor[0], ForegroundColor[1], ForegroundColor[2], ForegroundColor[3]
						});

					x += ch.advance >> 6;
				}

				CurrentWord.word = "";
				CurrentWord.xSize = 0;
			}
			else {
				const Character& ch = Atlas->characters[c];
				float charPixelSize = static_cast<float>(ch.advance >> 6);

				CurrentWord.xSize += charPixelSize;

				if (x + CurrentWord.xSize > Registry::DisplaySize[0] - 15) {
					CurrentWord.newLine = true;
				}

				CurrentWord.word += c;
			}
		}

		for (char l : CurrentWord.word) {
			const Character& ch = Atlas->characters[l];
			float xpos = x + ch.xBearing;
			float ypos = y + (Atlas->BaseLine - ch.yBearing);

			glyphs.push_back({
				xpos, ypos,
				static_cast<float>(ch.xSize), static_cast<float>(ch.ySize),
				ch.uOrigin, ch.vOrigin,
				ch.uSize, ch.vSize,
				ForegroundColor[0], ForegroundColor[1], ForegroundColor[2], ForegroundColor[3]
				});

			x += ch.advance >> 6;
		}

		RenderedBounds[0] = x - StartPosition[0];
		RenderedBounds[1] = (y - StartPosition[1]) + FontSize;

		GlyphSize = glyphs.size();

		glBindBuffer(GL_ARRAY_BUFFER, InstanceVBO);
		glBufferData(GL_ARRAY_BUFFER, glyphs.size() * sizeof(GlyphInstance),
			glyphs.data(), GL_DYNAMIC_DRAW
		);
	}

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	Registry::TextShaderInstance->Use();

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, Atlas->textureID);

	glBindVertexArray(QuadVAO);
	glDrawElementsInstanced(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0, static_cast<GLsizei>(GlyphSize));
	glBindVertexArray(0);

	glDisable(GL_BLEND);

	return DidChange;
}