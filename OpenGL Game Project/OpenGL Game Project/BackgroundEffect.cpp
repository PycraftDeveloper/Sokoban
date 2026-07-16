#include <vector>

#include "BackgroundEffect.hpp"
#include "Display.hpp"
#include "Registry.hpp"
#include "Shader.hpp"
#include "GeometryUtils.hpp"

Color::Color() {
	r = (rand() % 255) / 255.0f;
	g = (rand() % 255) / 255.0f;
	b = (rand() % 255) / 255.0f;

	dr = ((float)rand() / RAND_MAX) * 0.002f - 0.001f;
	dg = ((float)rand() / RAND_MAX) * 0.002f - 0.001f;
	db = ((float)rand() / RAND_MAX) * 0.002f - 0.001f;
}

void Color::Get(float* out) {
	out[0] = r;
	out[1] = g;
	out[2] = b;

	r += dr;
	g += dg;
	b += db;

	if (r > 1) {
		r = 1;
		dr = -((float)rand() / RAND_MAX) * 0.001f;
	}
	else if (r < 0) {
		r = 0;
		dr = ((float)rand() / RAND_MAX) * 0.001f;
	}

	if (g > 1) {
		g = 1;
		dg = -((float)rand() / RAND_MAX) * 0.001f;
	}
	else if (g < 0) {
		g = 0;
		dg = ((float)rand() / RAND_MAX) * 0.001f;
	}

	if (b > 1) {
		b = 1;
		db = -((float)rand() / RAND_MAX) * 0.001f;
	}
	else if (b < 0) {
		b = 0;
		db = ((float)rand() / RAND_MAX) * 0.001f;
	}
}

BackgroundEffect::BackgroundEffect() {
	srand(static_cast<unsigned int>(time({})));

	for (unsigned int i = 0; i < 4; i++) {
		ColoredPoints[i] = new Color();
	}

	ShaderInstance = new Shader("shader/ColoredVertexes");

	glGenVertexArrays(1, &vao);
	glGenBuffers(1, &vbo);
	glGenBuffers(1, &ibo);

	std::vector<unsigned int> IndexBufferData;
	IndexBufferData.push_back(0);
	IndexBufferData.push_back(1);
	IndexBufferData.push_back(2);
	IndexBufferData.push_back(1);
	IndexBufferData.push_back(3);
	IndexBufferData.push_back(2);

	glBindVertexArray(vao);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, IndexBufferData.size() * sizeof(unsigned int), IndexBufferData.data(), GL_STATIC_DRAW);

	// geometry generation <- waiting for assignment set
	std::vector<TexCoordVertex> VertexBufferData = std::vector<TexCoordVertex>();
	VertexBufferData.push_back({ 0, static_cast<float>(Registry::DisplaySize[1]), 0, 1 });
	VertexBufferData.push_back({ static_cast<float>(Registry::DisplaySize[0]), static_cast<float>(Registry::DisplaySize[1]), 1, 1 });
	VertexBufferData.push_back({ 0, 0, 0, 0 });
	VertexBufferData.push_back({ static_cast<float>(Registry::DisplaySize[0]), 0, 1, 0 });

	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	glBufferData(GL_ARRAY_BUFFER, VertexBufferData.size() * sizeof(TexCoordVertex), VertexBufferData.data(), GL_STATIC_DRAW);

	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(TexCoordVertex), (void*)0);

	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(TexCoordVertex), (void*)offsetof(TexCoordVertex, u));
	glEnableVertexAttribArray(1);
}

BackgroundEffect::~BackgroundEffect() {
	if (glIsBuffer(vbo)) {
		glDeleteBuffers(1, &vbo);
	}

	if (glIsBuffer(ibo)) {
		glDeleteBuffers(1, &ibo);
	}

	if (glIsVertexArray(vao)) {
		glDeleteVertexArrays(1, &vao);
	}

	delete ShaderInstance;
	ShaderInstance = nullptr;

	for (unsigned int i = 0; i < 4; i++) {
		delete ColoredPoints[i];
		ColoredPoints[i] = nullptr;
	}
}

void BackgroundEffect::Render() {
	float Projection[16];
	Registry::DisplayInstance->GetOrthographicProjection(Projection);

	ShaderInstance->Use();
	glUniformMatrix4fv(glGetUniformLocation(ShaderInstance->Get(), "OrthDisplayProj"), 1, GL_FALSE, Projection);

	float ColorData[3];
	ColoredPoints[0]->Get(ColorData);
	glUniform3f(glGetUniformLocation(ShaderInstance->Get(), "topLeft"), ColorData[0], ColorData[1], ColorData[2]);

	ColoredPoints[1]->Get(ColorData);
	glUniform3f(glGetUniformLocation(ShaderInstance->Get(), "topRight"), ColorData[0], ColorData[1], ColorData[2]);

	ColoredPoints[2]->Get(ColorData);
	glUniform3f(glGetUniformLocation(ShaderInstance->Get(), "bottomLeft"), ColorData[0], ColorData[1], ColorData[2]);

	ColoredPoints[3]->Get(ColorData);
	glUniform3f(glGetUniformLocation(ShaderInstance->Get(), "bottomRight"), ColorData[0], ColorData[1], ColorData[2]);

	glBindVertexArray(vao);
	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}