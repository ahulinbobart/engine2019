#pragma once
#include "glm/glm.hpp"
#include <string>

class Preferences
{
public:
	glm::vec2 resolution;
	bool fullscreen;

	Preferences();
	~Preferences();
	void readPreferences(std::string filename);
	void savePreferences(std::string filename);
};

