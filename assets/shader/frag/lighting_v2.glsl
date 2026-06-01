#version 330 core

in vec4 vColor;
in vec3 vWorldPosition;
in vec3 vNormal;

out vec4 fFragColor;

uniform vec3 uCameraPosition;

uniform float uAmbientStrength;
uniform vec3 uLightPos;
uniform vec3 uLightColor;

float specularStrength = 0.5;
float shininess = 16.0;

void main()
{
	vec3 norm = normalize(vNormal);

	vec3 lightDir = normalize(uLightPos - vWorldPosition);
	vec3 viewDir = normalize(uCameraPosition - vWorldPosition);
	vec3 reflectDir = reflect(-lightDir, norm);

	// ambient
	vec3 ambient = uAmbientStrength * uLightColor;

	// diffuse
	float diff = max(dot(norm, lightDir), 0.0);
	vec3 diffuse = diff * uLightColor;

	float spec = pow(max(dot(viewDir, reflectDir), 0.0), shininess);
	vec3 specular = specularStrength * spec * uLightColor;

	vec3 result = (ambient + diffuse + specular) * vColor.xyz;

	float rim = 1.0 - max(dot(viewDir, norm), 0.0);
	rim = pow(rim, 3.0);
	vec3 rimColor = rim * uLightColor * 0.4;

	result += rimColor;

	// Reinhard tone mapping
	result = result / (result + vec3(1.0));

	// gamma correction
	result = pow(result, vec3(1.0 / 2.2));

	fFragColor = vec4(result, 1.0);
}
