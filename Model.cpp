#include "Model.h"

Model::Model(string  path)
{
	numBones = 0;
	loadModel(path);
}

Model::~Model()
{
	//meshes.clear();
	//for (unsigned int j = 0; j < loadedTextures.size(); j++)
	//	glDeleteTextures(1, &loadedTextures[j].id);
	cout << "deleted model" << endl;
}

void Model::Draw(shader _shader)
{
	for (unsigned int i = 0; i < meshes.size(); i++)
	{
		meshes[i].Draw(_shader);
	}
}

void Model::loadModel(string path)
{
	Assimp::Importer imp;
	const aiScene *scene = imp.ReadFile(path, aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_CalcTangentSpace);

	if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
	{
		cout << "Import error:" << imp.GetErrorString() << endl;
		return;
	}

	aiMatrix4x4 rootTransformInverse = scene->mRootNode->mTransformation.Inverse();
	directory = path.substr(0, path.find_last_of('/'));
	processNode(scene->mRootNode, scene);
	//load animations
}

void Model::processNode(aiNode * node, const aiScene * scene)
{
	//add node's meshes
	for (unsigned int i = 0; i < node->mNumMeshes; i++)
	{
		aiMesh *mesh = scene->mMeshes[node->mMeshes[i]];
		meshes.push_back(processMesh(mesh, scene));
	}

	//repeat for children
	for (unsigned int i = 0; i < node->mNumChildren; i++)
	{
		processNode(node->mChildren[i], scene);
	}
}

Mesh Model::processMesh(aiMesh * mesh, const aiScene * scene)
{
	vector<Vertex> vertices;
	vector<Texture> textures;
	vector<unsigned int> indices;
	
	for (unsigned int i = 0; i < mesh->mNumVertices; i++)
	{
		Vertex vert;
		//positions, mormals, uvs
		vert.Position.x = mesh->mVertices[i].x;
		vert.Position.y = mesh->mVertices[i].y;
		vert.Position.z = mesh->mVertices[i].z;

		vert.Normal.x = mesh->mNormals[i].x;
		vert.Normal.y = mesh->mNormals[i].y;
		vert.Normal.z = mesh->mNormals[i].z;

		if (mesh->mTextureCoords[0])
		{
			vert.TexCoord.x = mesh->mTextureCoords[0][i].x;
			vert.TexCoord.y = mesh->mTextureCoords[0][i].y;
		}
		else
		{
			vert.TexCoord.x = 0.0f;
			vert.TexCoord.y = 0.0f;
		}

		if (mesh->HasTangentsAndBitangents())
		{
			vert.Tangent.x = mesh->mTangents[i].x;
			vert.Tangent.y = mesh->mTangents[i].y;
			vert.Tangent.z = mesh->mTangents[i].z;
			vert.Bitangent.x = mesh->mBitangents[i].x;
			vert.Bitangent.y = mesh->mBitangents[i].y;
			vert.Bitangent.z = mesh->mBitangents[i].z;
		}

		vertices.push_back(vert);

	}

		if (mesh->HasBones())
		{
			for (unsigned int i = 0; i < mesh->mNumBones; i++)
			{
				unsigned int index = 0;
				string boneName(mesh->mBones[i]->mName.data);
				if (BoneMapping.find(boneName) == BoneMapping.end())
				{
					//add bone to map and bones list
					index = numBones;
					numBones++;
					BoneData newBone;
					bones.push_back(newBone);
					BoneMapping[boneName] = index;
					bones[index].BoneName = boneName;
					bones[index].Offset = aiMatrixToGlm(&(mesh->mBones[i]->mOffsetMatrix));
				}
				else
				{
					//bone is already in map
					index = BoneMapping[boneName];
				}

				for (unsigned int j = 0; j < mesh->mBones[i]->mNumWeights; j++)
				{
					unsigned int vertexID = mesh->mBones[i]->mWeights[j].mVertexId;
					float weight = mesh->mBones[i]->mWeights[j].mWeight;
					FindUnusedWeight(vertices[vertexID], index, weight);
					//put the bone at the first nonzero weight

				}
			}
		}
		else
		{
			//no bones in the mesh
		}

	//indices
	for (unsigned int i = 0; i < mesh->mNumFaces; i++)
	{
		aiFace face = mesh->mFaces[i];
		for (unsigned int j = 0; j < face.mNumIndices; j++)
			indices.push_back(face.mIndices[j]);
	}
	
	//materials
	if (mesh->mMaterialIndex >= 0)
	{
		aiMaterial *mat = scene->mMaterials[mesh->mMaterialIndex];
		//diffuse textures
		vector<Texture> diffuse = loadMaterialTextures(mat, aiTextureType_DIFFUSE, "texture_diffuse");
		textures.insert(textures.end(), diffuse.begin(), diffuse.end());
		//specular textures
		vector<Texture> specular = loadMaterialTextures(mat, aiTextureType_SPECULAR, "texture_specular");
		textures.insert(textures.end(), specular.begin(), specular.end());
		//height/normal maps
		vector<Texture> normal = loadMaterialTextures(mat, aiTextureType_HEIGHT, "texture_normal");
		textures.insert(textures.end(), normal.begin(), normal.end());
		vector<Texture> height = loadMaterialTextures(mat, aiTextureType_AMBIENT, "texture_height");
		textures.insert(textures.end(), height.begin(), height.end());
	}

	return Mesh(vertices, indices, textures);
}

void Model::FindUnusedWeight(Vertex &v, unsigned int boneIndex, float weight)
{
	for (unsigned int k = 0; k < 4; k++) {
		if (v.Bones.weight[k] == 0.0)
		{
			v.Bones.id[k] = boneIndex;
			v.Bones.weight[k] = weight;
			return;
		}
	}
}

vector<Texture> Model::loadMaterialTextures(aiMaterial * material, aiTextureType type, string typeName)
{
	vector<Texture> textures;
	for (unsigned int i = 0; i < material->GetTextureCount(type); i++)
	{

		aiString str;
		material->GetTexture(type, i, &str);
		bool loaded = false;
		for (unsigned int j = 0; j < loadedTextures.size(); j++)
		{
			if (std::strcmp(loadedTextures[j].path.data(), str.C_Str()) == 0)
			{
				textures.push_back(loadedTextures[j]);
				loaded = true;
				break;
			}
		}
		if (!loaded)
		{
			Texture tex;
			tex.id = TextureFromFile(str.C_Str(), directory);
			tex.type = typeName;
			tex.path = str.C_Str();
			textures.push_back(tex);
			loadedTextures.push_back(tex);
		}
	}
	return textures;
}

unsigned int Model::TextureFromFile(const char * path, string directory)
{
	string fileName = string(path);
	fileName = directory + '/' + fileName;
	unsigned int texture;
	glGenTextures(1, &texture);
	glBindTexture(GL_TEXTURE_2D, texture);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	stbi_set_flip_vertically_on_load(true);

	int width, height, components;
	unsigned char *textureData = stbi_load(fileName.c_str(), &width, &height, &components, 0);
	
	if(!textureData)
	{
		const char *failure = stbi_failure_reason();
		cout << "Texture loading failed:" << fileName << std::endl;
		cout << failure << std::endl;
	}
	else
	{
		GLenum format;
		if (components == 1)
			format = GL_RED;
		else if (components == 3)
			format = GL_RGB;
		else if (components == 4)
			format = GL_RGBA;

		glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, textureData);
		glGenerateMipmap(GL_TEXTURE_2D);
	}

	stbi_image_free(textureData);
	return texture;
}

glm::mat4 Model::aiMatrixToGlm(const aiMatrix4x4 * from)
{
	glm::mat4 to;
	to[0][0] = from->a1;
	to[0][1] = from->b1;
	to[0][2] = from->c1;
	to[0][3] = from->d1;
	to[1][0] = from->a2;
	to[1][1] = from->b2;
	to[1][2] = from->c2;
	to[1][3] = from->d2;
	to[2][0] = from->a3;
	to[2][1] = from->b3;
	to[2][2] = from->c3;
	to[2][3] = from->d3;
	to[3][0] = from->a4;
	to[3][1] = from->b4;
	to[3][2] = from->c4;
	to[3][3] = from->d4;
	return to;
}

