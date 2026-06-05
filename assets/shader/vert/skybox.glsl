#version 330 core

layout(location = 0) in vec3 aVertexPosition;
layout(location = 1) in vec4 aVertexColor;

uniform mat4 uView;
uniform mat4 uProj;

uniform vec3 uModelPosition;
uniform vec3 uModelScale;

out vec4 vColor;
out vec3 vTexCoord;

void main()
{
	vColor = aVertexColor;
	vTexCoord = aVertexPosition;

	mat4 view = mat4(mat3(uView));

	vec4 pos = uProj * view * vec4(aVertexPosition, 1.0);

	gl_Position = pos.xyww;
}
