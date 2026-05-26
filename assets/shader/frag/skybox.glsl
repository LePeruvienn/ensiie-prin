#version 330 core

in vec4 vColor;
out vec4 fFragColor;

void main()
{
	fFragColor = vec4(0.0, 0.0f, vColor.r, 1.0);
}
