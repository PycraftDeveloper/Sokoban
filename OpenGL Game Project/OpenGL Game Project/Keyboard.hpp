#pragma once

#include <iostream>

#define GLFW_PRESS 1
#define GLFW_KEY_W 87
#define GLFW_KEY_A 65
#define GLFW_KEY_S 83
#define GLFW_KEY_D 68
#define GLFW_KEY_ESCAPE 256
#define GLFW_KEY_UP 265
#define GLFW_KEY_DOWN 264
#define GLFW_KEY_LEFT 263
#define GLFW_KEY_RIGHT 262

struct GLFWwindow;

class Keyboard {
private:
	static bool UpKeyPressed;
	static bool DownKeyPressed;
	static bool LeftKeyPressed;
	static bool RightKeyPressed;
	static bool EscapeKeyPressed;

public:
	static void UpdateKeyboardState(GLFWwindow* window, int key, int scancode, int action, int mods) {
		UpKeyPressed = (key == GLFW_KEY_UP || key == GLFW_KEY_W) && action == GLFW_PRESS;
		DownKeyPressed = (key == GLFW_KEY_DOWN || key == GLFW_KEY_S) && action == GLFW_PRESS;
		LeftKeyPressed = (key == GLFW_KEY_LEFT || key == GLFW_KEY_A) && action == GLFW_PRESS;
		RightKeyPressed = (key == GLFW_KEY_RIGHT || key == GLFW_KEY_D) && action == GLFW_PRESS;
		EscapeKeyPressed = key == GLFW_KEY_ESCAPE && action == GLFW_PRESS;
	}

	inline bool GetUpKeyPressed() {
		bool KeyState = UpKeyPressed;
		UpKeyPressed = false;
		return KeyState;
	}

	inline bool GetDownKeyPressed() {
		bool KeyState = DownKeyPressed;
		DownKeyPressed = false;
		return KeyState;
	}

	inline bool GetLeftKeyPressed() {
		bool KeyState = LeftKeyPressed;
		LeftKeyPressed = false;
		return KeyState;
	}

	inline bool GetRightKeyPressed() {
		bool KeyState = RightKeyPressed;
		RightKeyPressed = false;
		return KeyState;
	}

	inline bool GetEscapeKeyPressed() {
		bool KeyState = EscapeKeyPressed;
		EscapeKeyPressed = false;
		return KeyState;
	}
};