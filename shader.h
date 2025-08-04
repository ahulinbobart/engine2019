#pragma once
#include "GL/glew.h"
#include "GLFW/glfw3.h"
#include <string>
#include <fstream>
#include <iostream>
#include <sstream>
#include "glm/glm.hpp"

class shader
{
public:

	GLuint id;
	shader(std::string vertFile, std::string fragFile);
	~shader();

	void setInt(const std::string &name, int value) const;
	void setFloat(const std::string &name, float value) const;
	void setVec3(const std::string &name, glm::vec3 value);
	void setVec4(const std::string &name, glm::vec4 value);
	void setMatrix4f(const std::string & name, glm::mat4 value);

	void setUniform4fv(const std::string & name, int count, float * value);

	void useShader();
};

