#include <iostream>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "Display.hpp"
#include "Mouse.hpp"
#include "Registry.hpp"
#include "Keyboard.hpp"
#include "Shader.hpp"

Display::Display() {
	glfwInit();

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
}

Display::~Display() {
	if (window != nullptr) {
		glfwDestroyWindow(window);
	}

	glfwTerminate();
}

GLFWmonitor* GetMonitorAtPoint(unsigned int* Point) {
	int count;

	GLFWmonitor** monitors = glfwGetMonitors(&count);

	for (int i = 0; i < count; i++) {
		int mx, my;
		glfwGetMonitorPos(monitors[i], &mx, &my);

		unsigned int Monitor_X_Position = (unsigned int)mx;
		unsigned int Monitor_Y_Position = (unsigned int)my;

		const GLFWvidmode* mode = glfwGetVideoMode(monitors[i]);

		if (Point[0] >= Monitor_X_Position && Point[0] < Monitor_X_Position + mode->width &&
			Point[1] >= Monitor_Y_Position && Point[1] < Monitor_Y_Position + mode->height) {
			// Found the monitor where the mouse cursor is
			return monitors[i];
		}
	}

	// Fallback
	return glfwGetPrimaryMonitor();
}

GLFWmonitor* GetTargetMonitor(GLFWwindow* window) {
	int Window_X_Position, Window_Y_Position;
	glfwGetWindowPos(window, &Window_X_Position, &Window_Y_Position);

	double Mouse_X_Position, Mouse_Y_Position;
	glfwGetCursorPos(window, &Mouse_X_Position, &Mouse_Y_Position);

	unsigned int Point[2] = {
		(unsigned int)(Mouse_X_Position + Window_X_Position),
		(unsigned int)(Mouse_Y_Position + Window_Y_Position) };

	return GetMonitorAtPoint(Point);
}

void Display::UpdateSharedProjections() {
	// Update projections
	float Projection[16];
	GetOrthographicProjection(Projection);

	Registry::GenericShaderInstance->Use();
	glUniformMatrix4fv(glGetUniformLocation(Registry::GenericShaderInstance->Get(),
		"OrthDisplayProj"),
		1, GL_FALSE, Projection);
	Registry::TilemapShaderInstance->Use();
	glUniformMatrix4fv(glGetUniformLocation(Registry::TilemapShaderInstance->Get(),
		"OrthDisplayProj"),
		1, GL_FALSE, Projection);
	Registry::TextShaderInstance->Use();
	glUniformMatrix4fv(glGetUniformLocation(Registry::TextShaderInstance->Get(),
		"OrthDisplayProj"),
		1, GL_FALSE, Projection);
	Registry::ParticleShaderInstance->Use();
	glUniformMatrix4fv(glGetUniformLocation(Registry::ParticleShaderInstance->Get(),
		"OrthDisplayProj"),
		1, GL_FALSE, Projection);
}

void Display::Create(unsigned int* Size, Display_Create_Kwargs kwargs) {
	glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);

	GLFWwindow* TemporaryWindow = glfwCreateWindow(
		1,
		1,
		"Nothin' to see here.",
		NULL,
		NULL);

	GLFWmonitor* TargetMonitor = GetTargetMonitor(TemporaryWindow);
	glfwDestroyWindow(TemporaryWindow);

	const GLFWvidmode* Mode = glfwGetVideoMode(TargetMonitor);
	int Monitor_Width = Mode->width;
	int Monitor_Height = Mode->height;
	int Monitor_RefreshRate = Mode->refreshRate;

	glfwWindowHint(GLFW_VISIBLE, GLFW_TRUE);
	glfwWindowHint(GLFW_REFRESH_RATE, Monitor_RefreshRate);

	window = glfwCreateWindow(Monitor_Width, Monitor_Height, kwargs.Caption.c_str(), TargetMonitor, NULL); // fullscreen
	//window = glfwCreateWindow(Monitor_Width, Monitor_Height, kwargs.Caption.c_str(), NULL, NULL); // windowed
	glfwSetWindowMonitor(window, TargetMonitor, 0, 0, Monitor_Width, Monitor_Height, Monitor_RefreshRate);

	if (window == NULL) {
		std::cout << "Failed to create window!" << std::endl;
		glfwTerminate();
		throw std::runtime_error("Failed to create window!");
	}

	glfwMakeContextCurrent(window);
	glfwSwapInterval(1);
	gladLoadGL();

	glViewport(0, 0, Monitor_Width, Monitor_Height);

	glfwSetCursorPosCallback(window, Registry::MouseInstance->UpdateCursorPosition);
	glfwSetMouseButtonCallback(window, Registry::MouseInstance->UpdateMouseButtonClicked);
	glfwSetScrollCallback(window, Registry::MouseInstance->UpdateScrollPosition);
	glfwSetKeyCallback(window, Registry::KeyboardInstance->UpdateKeyboardState);

	Registry::DisplaySize[0] = Monitor_Width;
	Registry::DisplaySize[1] = Monitor_Height;
}

void Display::GetOrthographicProjection(float* out) {
	if (OrthographicProjectionSet) {
		out[0] = OrthographicProjection[0];
		out[1] = OrthographicProjection[1];
		out[2] = OrthographicProjection[2];
		out[3] = OrthographicProjection[3];
		out[4] = OrthographicProjection[4];
		out[5] = OrthographicProjection[5];
		out[6] = OrthographicProjection[6];
		out[7] = OrthographicProjection[7];
		out[8] = OrthographicProjection[8];
		out[9] = OrthographicProjection[9];
		out[10] = OrthographicProjection[10];
		out[11] = OrthographicProjection[11];
		out[12] = OrthographicProjection[12];
		out[13] = OrthographicProjection[13];
		out[14] = OrthographicProjection[14];
		out[15] = OrthographicProjection[15];
		return;
	}

	OrthographicProjection[0] = 2.0f / Registry::DisplaySize[0];
	OrthographicProjection[5] = -2.0f / Registry::DisplaySize[1];
	OrthographicProjection[10] = -1.0f;
	OrthographicProjection[12] = -1.0f;
	OrthographicProjection[13] = 1.0f;
	OrthographicProjection[15] = 1.0f;

	OrthographicProjectionSet = true;
}

void Display::Refresh() {
	glfwSwapBuffers(window);
	glfwPollEvents();

	int NewSize[2];

	glfwGetWindowSize(window, &NewSize[0], &NewSize[1]);

	if (NewSize[0] != Registry::DisplaySize[0] || NewSize[1] != Registry::DisplaySize[1]) {
		OrthographicProjectionSet = false;
		Registry::DisplaySize[0] = NewSize[0];
		Registry::DisplaySize[1] = NewSize[1];
	}

	Registry::MouseInstance->Reset();
}