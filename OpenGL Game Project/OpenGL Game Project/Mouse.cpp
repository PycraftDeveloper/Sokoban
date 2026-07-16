#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "Mouse.hpp"
#include "Registry.hpp"
#include "Display.hpp"

float Mouse::Pos[2] = { 0, 0 };
bool Mouse::IsClicked = false;
float Mouse::Scroll = 0.0f;

Mouse::Mouse() {
	handCursor = glfwCreateStandardCursor(GLFW_HAND_CURSOR);
	arrowCursor = glfwCreateStandardCursor(GLFW_ARROW_CURSOR);
}

void Mouse::Reset() {
	if (IsMouseHovering) {
		glfwSetCursor(Registry::DisplayInstance->window, handCursor);
	}
	else {
		glfwSetCursor(Registry::DisplayInstance->window, arrowCursor);
	}
	IsMouseHovering = false;
}