#pragma once
#include "shader.h"
#include <vector>
#include "Mesh.h"
#include <string>
#include <map>
#include "assimp/Importer.hpp"
#include "assimp/scene.h"
#include "assimp/postprocess.h"
#include "stb_image.h"
#include "glm/gtc/quaternion.hpp"
using namespace std;

struct BoneData {
	string BoneName;
	glm::mat4 Offset;
};

struct BoneAnimationFrame {
	unsigned int BoneID;
	glm::vec3 position;
	glm::quat rotation;
	glm::vec3 scale;
	
};

struct Animation {
	double Duration, TicksPerSecond;
	vector<BoneAnimationFrame> Channels;
};

class Model
{
public:
	Model(string path);
	~Model();
	void Draw(shader _shader);
	void DrawAnimatedFrame(shader _shader, string animationName, float animationTime);
private:
	map<string, unsigned int> BoneMapping;
	map<string, unsigned int> AnimationMap;
	vector<Texture> loadedTextures;
	vector<Mesh> meshes;
	vector<Animation> animations;
	vector<BoneData> bones;
	string directory;
	unsigned int numBones;
	glm::mat4* GetBoneTransforms(string animationName, float animationTime);
	void loadAnimations(const aiScene *scene);
	void loadModel(string path);
	void processNode(aiNode *node, const aiScene *scene);
	Mesh processMesh(aiMesh *mesh, const aiScene *scene);
	vector<Texture> loadMaterialTextures(aiMaterial *material, aiTextureType type, string typeName);
	unsigned int TextureFromFile(const char *path, string directory);
	glm::mat4 aiMatrixToGlm(const aiMatrix4x4 *from);
	void FindUnusedWeight(Vertex &v, unsigned int boneIndex, float weight);
};

