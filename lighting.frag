#version 330 core
layout (location = 0) out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D gPosition;
uniform sampler2D gNormal;
uniform sampler2D gAlbedoSpecular;

struct Light{
	vec3 Pos;
	vec3 Color;
	
	float Linear;
	float Quadratic;
	float Radius;
};
const int NUM_LIGHTS = 1;
uniform Light lights[NUM_LIGHTS];
uniform vec3 viewPos;

void main()
{
	vec3 FragPos = texture(gPosition, TexCoords).rgb;
	vec3 Normal = texture(gNormal, TexCoords).rgb;
	vec3 Diffuse = texture(gAlbedoSpecular, TexCoords).rgb;
	float Specular = texture(gAlbedoSpecular, TexCoords).a;

	vec3 lighting = Diffuse * 0.1;
	vec3 viewDir = normalize(viewPos - FragPos);

	for(int i = 0; i < NUM_LIGHTS; i++)
	{
		//distance between light and fragment
		float distance = length(lights[i].Pos - FragPos);
		if(distance < lights[i].Radius)
		{
			vec3 lightDir = normalize(lights[i].Pos - FragPos);
			vec3 diffuseCol = max(dot(Normal, lightDir), 0.0) * Diffuse * lights[i].Color;

			vec3 halfDir = normalize(lightDir + viewDir);
			float spec = pow(max(dot(Normal, halfDir), 0.0), 16.0);
			vec3 specularCol = lights[i].Color * spec * Specular;
			//vec3 specularCol = spec * Specular * vec3(1.0, 1.0, 1.0);

			float attenuation = 1.0 / (1.0 + lights[i].Linear * distance + lights[i].Quadratic * distance * distance);
			diffuseCol *= attenuation;
			specularCol *= attenuation;

			lighting += diffuseCol + specularCol;
		}
	}
	FragColor = vec4(lighting, 1.0);
}