#version 330 core

in vec4 vColor;
in vec3 vTexCoord;

out vec4 fFragColor;

uniform samplerCube uTextureCube;

void main()
{
	// fFragColor = vec4(0.0, 0.0f, vColor.r, 1.0);
	fFragColor = texture(uTextureCube, vTexCoord);
}
