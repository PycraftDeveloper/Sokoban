#include "Sprite.hpp"
#include "Display.hpp"

void Sprite::Render() {
	if (!CenterSet) {
		std::cout << "Center position is not set!" << std::endl;
		throw std::runtime_error("Center position not set!");
	}

	if (Changed) {
		Changed = false;

		float u0, u1, v0 = 0.0f, v1 = 1.0f;

		u0 = TileID; u1 = TileID + 1.0f / Constants::N_TILES;

		// geometry generation <- waiting for assignment set
		std::vector<TexCoordVertex> VertexBufferData = std::vector<TexCoordVertex>();
		VertexBufferData.push_back({ static_cast<float>(Center[0]) - Size, static_cast<float>(Center[1]) + Size, u0, v1 });
		VertexBufferData.push_back({ static_cast<float>(Center[0]) + Size, static_cast<float>(Center[1]) + Size, u1, v1 });
		VertexBufferData.push_back({ static_cast<float>(Center[0]) - Size, static_cast<float>(Center[1]) - Size, u0, v0 });
		VertexBufferData.push_back({ static_cast<float>(Center[0]) + Size, static_cast<float>(Center[1]) - Size, u1, v0 });

		std::vector<unsigned int> IndexBufferData;
		IndexBufferData.push_back(0);
		IndexBufferData.push_back(1);
		IndexBufferData.push_back(2);
		IndexBufferData.push_back(1);
		IndexBufferData.push_back(3);
		IndexBufferData.push_back(2);

		glBindVertexArray(vao);
		glBindBuffer(GL_ARRAY_BUFFER, vbo);
		glBufferData(GL_ARRAY_BUFFER, VertexBufferData.size() * sizeof(TexCoordVertex), VertexBufferData.data(), GL_STATIC_DRAW);

		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, IndexBufferData.size() * sizeof(unsigned int), IndexBufferData.data(), GL_STATIC_DRAW);

		glEnableVertexAttribArray(0);
		glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(TexCoordVertex), (void*)0);

		glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(TexCoordVertex), (void*)offsetof(TexCoordVertex, u));
		glEnableVertexAttribArray(1);
	}

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	Registry::TilemapShaderInstance->Use();

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, Registry::TextureTiles->Use());

	glBindVertexArray(vao);
	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

	glDisable(GL_BLEND);
}