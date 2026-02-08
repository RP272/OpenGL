#version 330 core

out vec4 FragColor;

in vec3 Normal;
in vec3 FragPos;
uniform vec3 cameraPos;

struct Material {
	sampler2D emission;
	sampler2D diffuse;
	sampler2D specular;
	float shininess;
};

in vec2 TexCoords;

uniform Material material;

struct Light {
	vec3 position;
	
	vec3 ambient;
	vec3 diffuse;
	vec3 specular;
};

uniform Light light;
uniform float time;

void main()
{
	// ambient
	vec3 ambient = light.ambient * vec3(texture(material.diffuse, TexCoords));

	// diffuse
	vec3 norm = normalize(Normal);
	vec3 lightDirection = normalize(light.position - FragPos);
	float diff = max( dot(norm, lightDirection), 0.0);
	vec3 diffuse = diff * light.diffuse * vec3(texture(material.diffuse, TexCoords));

	// specular
	vec3 viewDir = normalize(cameraPos - FragPos);
	vec3 reflectDir = reflect(-lightDirection, norm);
	float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
	vec3 specular = spec * light.specular * vec3(texture(material.specular, TexCoords));
	
	vec3 emission = vec3(0.0);
	if(texture(material.specular, TexCoords).rgb == vec3(0.0)){
		emission = vec3(texture(material.emission, TexCoords + vec2(0.0, time/4)));	
	}

	// Phong lighting
	vec3 result = ambient + diffuse + specular + emission;
	FragColor = vec4(result, 1.0f);
}