#version 330 core
in vec4 outColor;
in vec2 TextureCoord;

out vec4 FragColor;

uniform sampler2D texture1;
uniform sampler2D texture2;
uniform float mixValue;

void main()
{
	// FragColor = outColor;
	FragColor = mix(texture(texture1, TextureCoord), texture(texture2, TextureCoord), mixValue); 
}