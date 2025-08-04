#version 330 core
layout (location = 0) out vec3 gPosition;
layout (location = 1) out vec3 gNormal;
layout (location = 2) out vec4 gAlbedoSpecular;

in VS_OUT {
	vec3 FragPos;
	vec2 UV;
	mat3 TBN;
} vs_out;

uniform sampler2D texture_diffuse;
uniform sampler2D texture_specular;
uniform sampler2D texture_normal;

void main()
{
	gPosition = vs_out.FragPos;

	vec3 normal = normalize(texture(texture_normal, vs_out.UV).rgb * 2.0 - vec3(1.0));
	gNormal = normalize(vs_out.TBN * normal);

	gAlbedoSpecular.rgb = texture(texture_diffuse, vs_out.UV).rgb;

	gAlbedoSpecular.a = texture(texture_specular, vs_out.UV).r;
}