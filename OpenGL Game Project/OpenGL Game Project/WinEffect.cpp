#include <algorithm>

#include "WinEffect.hpp"
#include "Firework.hpp"
#include "Registry.hpp"
#include "GeometryUtils.hpp"
#include "Shader.hpp"
#include "Constants.hpp"
#include "Display.hpp"
#include "Text.hpp"

WinEffect::WinEffect()
{
	YouWinText = new Text();
	YouWinText->SetFont("NotoSans-Regular.ttf");
	YouWinText->SetFontSize(100);
	YouWinText->SetText("You Win!");
	YouWinText->SetForegroundColor(Constants::COLOR_GREEN);
	float Position[2] = { 9999, 9999 };
	YouWinText->SetStartPosition(Position);

	if (YouWinText->Render()) {
		float TextSize[2];
		YouWinText->GetRenderedBounds(TextSize);

		float Position[2] = { (Registry::DisplaySize[0] - TextSize[0]) / 2.0f, (Registry::DisplaySize[1] - TextSize[1]) / 2.0f };
		YouWinText->SetStartPosition(Position);
	}

	OverlayShaderInstance = new Shader("shader/Texture");
	TintShaderInstance = new Shader("shader/Tint");

	glGenVertexArrays(1, &vao);
	glGenBuffers(1, &vbo);
	glGenBuffers(1, &ibo);

	std::vector<unsigned int> IndexBufferData = {
		0, 1, 2,
		1, 3, 2
	};

	glBindVertexArray(vao);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER,
		IndexBufferData.size() * sizeof(unsigned int),
		IndexBufferData.data(),
		GL_STATIC_DRAW);

	std::vector<TexCoordVertex> VertexBufferData = {
		{ 0, static_cast<float>(Registry::DisplaySize[1]), 0, 0 },
		{ static_cast<float>(Registry::DisplaySize[0]), static_cast<float>(Registry::DisplaySize[1]), 1, 0 },
		{ 0, 0, 0, 1 },
		{ static_cast<float>(Registry::DisplaySize[0]), 0, 1, 1 }
	};

	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	glBufferData(GL_ARRAY_BUFFER,
		VertexBufferData.size() * sizeof(TexCoordVertex),
		VertexBufferData.data(),
		GL_STATIC_DRAW);

	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE,
		sizeof(TexCoordVertex), (void*)0);

	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE,
		sizeof(TexCoordVertex),
		(void*)offsetof(TexCoordVertex, u));

	// create two fbos, one read one write

	glGenFramebuffers(2, fbo);
	glGenTextures(2, texture);

	for (int i = 0; i < 2; i++)
	{
		glBindFramebuffer(GL_FRAMEBUFFER, fbo[i]);

		glBindTexture(GL_TEXTURE_2D, texture[i]);
		glTexImage2D(GL_TEXTURE_2D,
			0,
			GL_RGBA,
			Registry::DisplaySize[0],
			Registry::DisplaySize[1],
			0,
			GL_RGBA,
			GL_UNSIGNED_BYTE,
			nullptr);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

		glFramebufferTexture2D(GL_FRAMEBUFFER,
			GL_COLOR_ATTACHMENT0,
			GL_TEXTURE_2D,
			texture[i],
			0);

		glClearColor(0, 0, 0, 0);
		glClear(GL_COLOR_BUFFER_BIT);
	}

	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

WinEffect::~WinEffect() {
	if (glIsBuffer(vbo)) {
		glDeleteBuffers(1, &vbo);
	}

	if (glIsBuffer(ibo)) {
		glDeleteBuffers(1, &ibo);
	}

	if (glIsVertexArray(vao)) {
		glDeleteVertexArrays(1, &vao);
	}

	delete OverlayShaderInstance;
	OverlayShaderInstance = nullptr;

	delete TintShaderInstance;
	TintShaderInstance = nullptr;

	delete YouWinText;
	YouWinText = nullptr;

	if (glIsFramebuffer(fbo[0])) {
		glDeleteFramebuffers(1, &fbo[0]);
	}

	if (glIsFramebuffer(fbo[1])) {
		glDeleteFramebuffers(1, &fbo[1]);
	}

	if (glIsTexture(texture[0])) {
		glDeleteTextures(1, &texture[0]);
	}

	if (glIsTexture(texture[1])) {
		glDeleteTextures(1, &texture[1]);
	}
}

bool WinEffect::Render()
{
	bool out = false;

	float Projection[16];
	Registry::DisplayInstance->GetOrthographicProjection(Projection);

	// Illegal to draw into active fbo
	int prev = current_fbo;
	current_fbo = 1 - current_fbo;

	// Draw trails
	glBindFramebuffer(GL_FRAMEBUFFER, fbo[current_fbo]);
	glDisable(GL_BLEND);
	glClear(GL_COLOR_BUFFER_BIT);
	glViewport(0, 0, Registry::DisplaySize[0], Registry::DisplaySize[1]);

	OverlayShaderInstance->Use();
	glUniformMatrix4fv(
		glGetUniformLocation(OverlayShaderInstance->Get(), "OrthDisplayProj"),
		1, GL_FALSE, Projection);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, texture[prev]);

	glUniform1f(
		glGetUniformLocation(OverlayShaderInstance->Get(), "Fade"),
		0.9f); // larger -> larger trails

	glBindVertexArray(vao);
	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

	// Spawn emitters
	Duration -= Registry::DeltaTime;
	SpawnInterval -= Registry::DeltaTime;

	// Fade starts at -1 second after clean up, ends at -2
	if (Duration > -1.0f) {
		TintStrength = 1.0f;
	}
	else if (Duration > -2.0f) {
		float t = (Duration + 2.0f);
		TintStrength = t;
	}
	else {
		ParticleSystems.clear();
		out = true;
	}

	if (Duration > 0.0f && SpawnInterval <= 0)
	{
		SpawnInterval = (rand() % RAND_MAX) / static_cast<float>(RAND_MAX) * std::lerp(0.25f, 1.0f, Duration / 15.0f);
		ParticleSystems.push_back(new FireworkEffect());
	}

	// render emitters && GC finished emitters
	// Sort based on alpha (most to least) for correct blending
	std::sort(ParticleSystems.begin(), ParticleSystems.end(), [](FireworkEffect* a, FireworkEffect* b)
		{
			return a->Color[3] < b->Color[3];
		});

	for (std::size_t i = ParticleSystems.size(); i-- > 0; ) {
		if (ParticleSystems[i]->Render()) {
			delete ParticleSystems[i];
			ParticleSystems.erase(ParticleSystems.begin() + i);
		}
	}

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	glViewport(0, 0, Registry::DisplaySize[0], Registry::DisplaySize[1]);

	// Render tint

	TintShaderInstance->Use();
	glUniformMatrix4fv(
		glGetUniformLocation(TintShaderInstance->Get(), "OrthDisplayProj"),
		1, GL_FALSE, Projection);

	float TintColor[4];
	TintColor[0] = 0.0f;
	TintColor[1] = 0.0f;
	TintColor[2] = 0.0f;
	TintColor[3] = 0.7f * TintStrength;

	glUniform4fv(
		glGetUniformLocation(TintShaderInstance->Get(), "Tint"),
		1, TintColor); // no tint when presenting

	glBindVertexArray(vao);
	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

	// Render effect

	OverlayShaderInstance->Use();
	glUniform1f(
		glGetUniformLocation(OverlayShaderInstance->Get(), "Fade"),
		1.0f); // no fade when presenting

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, texture[current_fbo]);

	glBindVertexArray(vao);
	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

	glDisable(GL_BLEND);

	float Color[4];
	Color[0] = Constants::COLOR_GREEN[0];
	Color[1] = Constants::COLOR_GREEN[1];
	Color[2] = Constants::COLOR_GREEN[2];
	Color[3] = 1.0f * TintStrength;

	YouWinText->SetForegroundColor(Color);

	YouWinText->Render();

	return out;
}