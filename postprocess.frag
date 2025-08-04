#version 330 core
out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D hdrBuffer;
uniform float exposure;

void main()
{
	const float gamma = 2.2;
	vec3 hdrColor = texture(hdrBuffer, TexCoords).rgb;

	//vec3 mappedColor = hdrColor / (hdrColor + vec3(1.0));
	vec3 mappedColor = vec3(1.0) - exp(-hdrColor * exposure);
	mappedColor = pow(mappedColor, vec3(1.0 / gamma));
	FragColor = vec4(mappedColor, 1.0);
}