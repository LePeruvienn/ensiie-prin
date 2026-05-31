#version 330 core

layout(location = 0) in vec3 aVertexPosition;
layout(location = 1) in vec4 aVertexColor;
layout(location = 2) in vec3 aVertexNormal;

layout(location = 3) in vec3 aInstancePosition;
layout(location = 4) in vec3 aInstanceScale;
layout(location = 5) in vec3 aInstanceColor;

uniform mat4 uView;
uniform mat4 uProj;

uniform vec3 uModelScale;

out vec4 vColor;
out vec3 vWorldPosition;
out vec3 vNormal;

void main()
{
	vec3 scaledPos = aVertexPosition * aInstanceScale * uModelScale;
	vec3 worldPos = aInstancePosition + scaledPos;

	vWorldPosition = worldPos;
	vColor = vec4(aInstanceColor, 1.0);

	// les normal marche pas si toutes les valeur de scale ne sont pas les même
	vNormal = aVertexNormal; 

	gl_Position = uProj * uView * vec4(vWorldPosition, 1.0);
}
