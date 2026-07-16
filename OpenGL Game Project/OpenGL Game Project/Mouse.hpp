#pragma once

#include <iostream>

#define GLFW_PRESS   1

struct GLFWwindow;
struct GLFWcursor;

class Mouse {
private:
	static float Pos[2];
	static float Scroll;
	static bool IsClicked;

	GLFWcursor* handCursor;
	GLFWcursor* arrowCursor;

	bool IsMouseHovering = false;

public:
	Mouse();

	static void UpdateCursorPosition(GLFWwindow* window, double newXPos, double newYPos) {
		Pos[0] = static_cast<float>(newXPos);
		Pos[1] = static_cast<float>(newYPos);
	}

	static void UpdateMouseButtonClicked(GLFWwindow* window, int button, int action, int mods) {
		IsClicked = action == GLFW_PRESS;
	}

	static void UpdateScrollPosition(GLFWwindow* window, double xoffset, double yoffset) {
		Scroll = static_cast<float>(yoffset);
	}

	bool GetIsHovering(float* StartPosition, float* Size) {
		bool IsHoveringHere = Pos[0] >= StartPosition[0] && Pos[0] <= StartPosition[0] + Size[0] && Pos[1] >= StartPosition[1] && Pos[1] <= StartPosition[1] + Size[1];
		IsMouseHovering |= IsHoveringHere;
		return IsHoveringHere;
	}

	bool GetIsClicked() {
		bool tempClicked = IsClicked;
		IsClicked = false;
		return tempClicked;
	}

	float GetScroll() {
		float scroll = Scroll;
		Scroll = 0;
		return scroll;
	}

	void Reset();
};