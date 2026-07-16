#pragma once

#include <iostream>
#include <vector>

#include <glad/glad.h>

#include "Shader.hpp"
#include "Texture.hpp"
#include "GeometryUtils.hpp"
#include "Registry.hpp"
#include "Constants.hpp"

class Sprite {
protected:
	float PreviousCenter[2];
	float Center[2];
	float TileID; // 0 - 255
	float Size = 55;

	GLuint vbo, vao, ibo;

	bool Changed = true;
	bool CenterSet = false;
	bool FirstCenterSet = true;

public:
	Sprite() {
		if (Registry::TextureTiles == nullptr) {
			Registry::TextureTiles = new Texture();
			Registry::TextureTiles->LoadTexture("resources/spritesheet.png");
		}

		glGenVertexArrays(1, &vao);
		glGenBuffers(1, &vbo);
		glGenBuffers(1, &ibo);
	}

	~Sprite() {
		if (glIsBuffer(vbo)) {
			glDeleteBuffers(1, &vbo);
		}

		if (glIsBuffer(ibo)) {
			glDeleteBuffers(1, &ibo);
		}

		if (glIsVertexArray(vao)) {
			glDeleteVertexArrays(1, &vao);
		}
	}

	inline void SetSize(float newSize) {
		if (newSize == Size) {
			return;
		}
		Size = newSize;
		Changed = true;
	}

	inline float Get_X_Position() {
		return Center[0];
	}

	inline float Get_Y_Position() {
		return Center[1];
	}

	inline bool SetCenter(float* newCenter) {
		if (newCenter[0] == Center[0] && newCenter[1] == Center[1]) {
			return false;
		}

		float NewPreviousCenter[2];
		NewPreviousCenter[0] = Center[0];
		NewPreviousCenter[1] = Center[1];
		Center[0] = newCenter[0];
		Center[1] = newCenter[1];
		PreviousCenter[0] = NewPreviousCenter[0];
		PreviousCenter[1] = NewPreviousCenter[1];

		if (FirstCenterSet) {
			PreviousCenter[0] = newCenter[0];
			PreviousCenter[1] = newCenter[1];
			FirstCenterSet = false;
		}

		Changed = true;
		CenterSet = true;
		return true;
	}

	inline void SetTileID(float newTileID) {
		if (newTileID == TileID) {
			return;
		}

		TileID = newTileID;
		Changed = true;
	}

	inline float GetTileID() {
		return TileID;
	}

	void Render();

	void Undo() {
		SetCenter(PreviousCenter);
	}

	void ResetUndo() {
		PreviousCenter[0] = Center[0];
		PreviousCenter[1] = Center[1];
	}
};