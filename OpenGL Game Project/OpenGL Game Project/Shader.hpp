#pragma once

#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

class Shader {
private:
	GLuint ShaderProgram;

	inline std::string LoadShaderComponent(const std::string& path) {
		std::ifstream file(path);
		std::stringstream buffer;
		buffer << file.rdbuf();
		return buffer.str();
	}

	inline GLuint CompileShader(GLenum type, const std::string& source) {
		GLuint shader = glCreateShader(type);
		const char* src = source.c_str();
		glShaderSource(shader, 1, &src, nullptr);
		glCompileShader(shader);

		// Check for compile errors
		GLint success;
		glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
		if (!success) {
			char log[512];
			glGetShaderInfoLog(shader, 512, nullptr, log);

			if (type == GL_VERTEX_SHADER) {
				std::cout << "Unable to compile vertex shader due to the following errors:" << std::endl;
			}
			else {
				std::cout << "Unable to compile fragment shader due to the following errors:" << std::endl;
			}
			std::cout << log << std::endl;
			throw std::runtime_error("Shader Compilation Failed, please check the console for errors.");
		}

		return shader;
	}

	inline void CreateShaderProgram(const std::string& vertexPath, const std::string& fragmentPath) {
		std::string vertexCode = LoadShaderComponent(vertexPath);
		std::string fragmentCode = LoadShaderComponent(fragmentPath);

		GLuint vertexShader = CompileShader(GL_VERTEX_SHADER, vertexCode);
		GLuint fragmentShader = CompileShader(GL_FRAGMENT_SHADER, fragmentCode);

		ShaderProgram = glCreateProgram();
		glAttachShader(ShaderProgram, vertexShader);
		glAttachShader(ShaderProgram, fragmentShader);
		glLinkProgram(ShaderProgram);

		// Check linking errors
		GLint success;
		glGetProgramiv(ShaderProgram, GL_LINK_STATUS, &success);
		if (!success) {
			char log[512];
			glGetProgramInfoLog(ShaderProgram, 512, nullptr, log);
			throw std::runtime_error("Program Linking Failed:\n" + std::string(log));
		}

		glDeleteShader(vertexShader);
		glDeleteShader(fragmentShader);
	}

public:
	Shader(std::string FileName) {
		CreateShaderProgram(FileName + "//vertex_shader.glsl", FileName + "//fragment_shader.glsl");
	}

	inline void Use() {
		if (!glIsProgram(ShaderProgram)) {
			std::cout << "This shader program is not valid for use." << std::endl;
			throw std::runtime_error("Unusable shader program!");
		}

		glUseProgram(ShaderProgram);
	}

	inline GLuint Get() {
		return ShaderProgram;
	}
};