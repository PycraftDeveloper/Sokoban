#pragma once

#include <string>
#include <iostream>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

struct GLFWwindow;

struct Display_Create_Kwargs {
	std::string Caption = "This Display Has No Title";
};

class Display {
private:
	float OrthographicProjection[16] = { 0.0f };

public:
	GLFWwindow* window;

private:
	bool OrthographicProjectionSet = false;

public:
	Display();
	~Display();

	void Create(unsigned int* Size, Display_Create_Kwargs kwargs = {});

	inline void SetClearColor(float* Color) {
		glClearColor(Color[0], Color[1], Color[2], 1.0f);
	}

	inline void Clear() {
		glClear(GL_COLOR_BUFFER_BIT);
	}

	inline bool WindowShouldClose() {
		return glfwWindowShouldClose(window);
	}

	void Refresh();

	void UpdateSharedProjections();

	void GetOrthographicProjection(float* out);
};