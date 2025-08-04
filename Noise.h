#pragma once
#include <cstddef>
#include "glm/glm.hpp"

class Noise
{
public:

	Noise();
	~Noise();
	Noise(int seed);

	float Evaluate(glm::vec3 point);
	float Evaluate(glm::vec2 point);

	static void UnpackLittleUint32(int value, char * buffer);

	static int FastFloor(double x);

	static double Dot(int *g, double x, double y);
	static double Dot(int *g, double x, double y, double z);
	static double Dot(int *g, double x, double y, double z, double t);

	void Randomize(int seed);
};
