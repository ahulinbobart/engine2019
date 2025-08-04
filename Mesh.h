#pragma once
#include "glm/glm.hpp"
#include "GL/glew.h"
#include "GLFW/glfw3.h"
#include <string>
#include <vector>
#include "shader.h"
using namespace std;

struct VertexBone {
	unsigned int id[4];
	float weight[4];
};
struct Vertex {
	glm::vec3 Position, Normal;
	glm::vec2 TexCoord;
	glm::vec3 Tangent, Bitangent;
	VertexBone Bones;
};
struct Texture {
	unsigned int id;
	string type;
	string path;
};
class Mesh
{
public:

	
	vector<Vertex> vertices;
	vector<unsigned int> indices;
	vector<Texture> textures;
	vector<VertexBone> bones;

	Mesh(vector<Vertex> vertices, vector<unsigned int> indices, vector<Texture> textures);
	~Mesh();

	void Draw(shader _shader);

private:
	unsigned int VBO, VAO, EBO;
	void initMesh();
};