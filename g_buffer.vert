#version 330 core
layout (location = 0) in vec3 vPosition;
layout (location = 1) in vec3 vNormal;
layout (location = 2) in vec2 vTexCoord;
layout (location = 3) in vec3 vTangent;
layout (location = 4) in vec3 vBitangent;

out VS_OUT {
	vec3 FragPos;
	vec2 UV;
	mat3 TBN;
} vs_out;

uniform mat4 model;
uniform mat4 projView;

void main() 
{
	vec4 world = model * vec4(vPosition, 1.0);
	vs_out.FragPos = world.xyz;
	vs_out.UV = vTexCoord;

	mat3 normalMat = transpose(inverse(mat3(model)));

	vec3 T = normalize(normalMat * vTangent);
	vec3 N = normalize(normalMat * vNormal);
	//T = normalize(T - dot(T, N) * N);
	vec3 B = cross(N, T);

	//world space
	vs_out.TBN = mat3(T, B, N);

	gl_Position = projView * world;
}