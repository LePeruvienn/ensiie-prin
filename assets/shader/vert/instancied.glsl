#version 330 core

layout(location = 0) in vec3 aVertexPosition;
layout(location = 1) in vec4 aVertexColor;

layout(location = 2) in vec3 aInstancePosition;
layout(location = 3) in vec3 aInstanceScale;
layout(location = 4) in vec3 aInstanceColor;

uniform vec3 uCameraPosition;
uniform vec3 uCameraTarget;
uniform float uCameraFOV;
uniform float uAspectRatio;

out vec4 vColor;

void main()
{
	vColor = vec4(aInstanceColor, 1.0);
	
	// vvvv PROJECTION TEMPORAIRE !!!
	vec3 pos = (aInstancePosition + aVertexPosition) - uCameraPosition;

	float fov = 45.0;
	float near = 0.1;
	float f = 1.0 / tan(radians(fov) * 0.5);

	vec4 clipPos;

	clipPos.x = pos.x * f / uAspectRatio;
	clipPos.y = pos.y * f;
	clipPos.z = -pos.z;
	clipPos.w = pos.z;

	gl_Position = clipPos;

	// ^^^^^ PROJECTION TEMPORAIRE !!!
}
