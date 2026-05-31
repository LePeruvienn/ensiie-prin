#version 330 core

layout(location = 0) in vec3 aVertexPosition;
layout(location = 1) in vec4 aVertexColor;

uniform mat4 uView;
uniform mat4 uProj;

uniform vec3 uModelPosition;
uniform vec3 uModelScale;
uniform vec3 uModelColor;

out vec4 vColor;

void main()
{
	vColor = vec4(uModelColor, aVertexColor.a);

	vec3 worldPos = (aVertexPosition * uModelScale) + uModelPosition;

	gl_Position = uProj * uView * vec4(worldPos, 1.0);
}
