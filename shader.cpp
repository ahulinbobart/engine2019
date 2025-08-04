#include "shader.h"


shader::shader(std::string vertFilePath, std::string fragFilePath)
{
	//load strings
	std::string vertCode;
	std::string fragCode;
	std::ifstream vertFile;
	std::ifstream fragFile;
	
	vertFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
	fragFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);

	try {
		std::stringstream vertStream;
		vertFile.open(vertFilePath);
		vertStream << vertFile.rdbuf();
		vertFile.close();
		vertCode = vertStream.str();

		std::stringstream fragStream;
		fragFile.open(fragFilePath);
		fragStream << fragFile.rdbuf();
		fragFile.close();
		fragCode = fragStream.str();
	}
	catch (std::ifstream::failure e) {
		std::cout << "shader file missing" << std::endl;
	}

	const char * vertShaderCode = vertCode.c_str();
	const char * fragShaderCode = fragCode.c_str();
	//compile shaders
	int success = 0;
	char log[512];

	GLuint vert = glCreateShader(GL_VERTEX_SHADER);
	GLuint frag = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(vert, 1, &vertShaderCode, NULL);
	glCompileShader(vert);
	glGetShaderiv(vert, GL_COMPILE_STATUS, &success);
	if (!success) {
		std::cout << vertShaderCode;
		glGetShaderInfoLog(vert, 512, NULL, log);
		std::cout << "vertex shader compilation failed" << log << std::endl;
	}
	glShaderSource(frag, 1, &fragShaderCode, NULL);
	glCompileShader(frag);
	glGetShaderiv(frag, GL_COMPILE_STATUS, &success);
	if (!success) {
		std::cout << fragShaderCode;
		glGetShaderInfoLog(frag, 512, NULL, log);
		std::cout << "fragment shader compilation failed" << log << std::endl;
	}

	id = glCreateProgram();
	glAttachShader(id, vert);
	glAttachShader(id, frag);
	glLinkProgram(id);
	glGetProgramiv(id, GL_LINK_STATUS, &success);
	if (!success) {
		glGetProgramInfoLog(id, 512, NULL, log);
		std::cout << "shader linking failed" << log << std::endl;
	}

	glDeleteShader(vert);
	glDeleteShader(frag);
}

shader::~shader()
{
}

void shader::setInt(const std::string & name, int value) const
{
	glUniform1i(glGetUniformLocation(id, name.c_str()), value);
}

void shader::setFloat(const std::string & name, float value) const
{
	glUniform1f(glGetUniformLocation(id, name.c_str()), value);
}

void shader::setVec3(const std::string & name, glm::vec3 value)
{
	glUniform3f(glGetUniformLocation(id, name.c_str()), value.x, value.y, value.z);
}

void shader::setVec4(const std::string & name, glm::vec4 value)
{
	glUniform4f(glGetUniformLocation(id, name.c_str()), value.x, value.y, value.z, value.w);
}

void shader::setMatrix4f(const std::string & name, glm::mat4 value)
{
	glUniformMatrix4fv(glGetUniformLocation(id, name.c_str()), 1, false, &value[0][0]);
}

void shader::setUniform4fv(const std::string & name, int count, float *value)
{
	glUniform4fv(glGetUniformLocation(id, name.c_str()), count, value);
}

void shader::useShader()
{
	glUseProgram(id);
}





