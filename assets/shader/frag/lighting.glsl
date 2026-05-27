#version 330 core

in vec4 vColor;
in vec3 vWorldPosition;
in vec3 vNormal;

out vec4 fFragColor;

uniform vec3 uCameraPosition;

float ambientStrength = 0.2;

vec3 lightPos = vec3(100.0, 100.0, 100.0);
vec3 lightColor = vec3(1.0, 1.0, 0.1);

float specularStrength = 0.5;
float shininess = 16.0;

void main()
{
	vec3 norm = normalize(vNormal);

	vec3 lightDir = normalize(lightPos - vWorldPosition);
	vec3 viewDir = normalize(uCameraPosition - vWorldPosition);
	vec3 reflectDir = reflect(-lightDir, norm);

	// ambient
	vec3 ambient = ambientStrength * lightColor;

	// diffuse
	float diff = max(dot(norm, lightDir), 0.0);
	vec3 diffuse = diff * lightColor;

	// specular ça marche pas bien 
	// float spec = pow(max(dot(viewDir, reflectDir), 0.0), shininess);
	// vec3 specular = specularStrength * spec * lightColor;

	vec3 specular = vec3(0.0, 0.0, 0.0);

	vec3 result = (ambient + diffuse + specular) * vColor.xyz;

	fFragColor = vec4(result, 1.0);
}
