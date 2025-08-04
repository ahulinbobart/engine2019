#include "Preferences.h"
#include <iostream>

Preferences::Preferences()
{
	resolution = glm::vec2(1280, 1024);
	fullscreen = false;
}

Preferences::~Preferences()
{
}

void Preferences::readPreferences(std::string filename)
{
	
}

void Preferences::savePreferences(std::string filename)
{
}
