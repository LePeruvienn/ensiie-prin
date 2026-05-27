#include "mesh.h"
#include "logger.h"
#include "vertex_layout.h"

#include "glad/glad.h"
#include <stdlib.h>
#include <string.h>

#define CUBE_VERTICES_AMOUNT 8
#define CUBE_INDICES_AMOUNT 36

struct mesh
{
	vertex* vertices;
	unsigned int vertices_amount;

	unsigned int* indices;
	unsigned int indices_amount;

	vertex_layout layout;
};

mesh create_cube()
{
	mesh m = malloc(sizeof(struct mesh));

	m->vertices = NULL;
	m->indices = NULL;

	m->vertices_amount = CUBE_VERTICES_AMOUNT;
	m->indices_amount = CUBE_INDICES_AMOUNT;

	vertex vertices[CUBE_VERTICES_AMOUNT] = {

		// Front face
		{-0.5, -0.5,  0.5, 255,   0,   0, 255},
		{ 0.5, -0.5,  0.5,   0, 255,   0, 255},
		{ 0.5,  0.5,  0.5,   0,   0, 255, 255},
		{-0.5,  0.5,  0.5, 255, 255,   0, 255},

		// Back face
		{-0.5, -0.5, -0.5, 255,   0, 255, 255},
		{ 0.5, -0.5, -0.5,   0, 255, 255, 255},
		{ 0.5,  0.5, -0.5, 255, 255, 255, 255},
		{-0.5,  0.5, -0.5,   0,   0,   0, 255}
	};

	unsigned int indices[CUBE_INDICES_AMOUNT] = {

		// Front
		0, 1, 2,
		2, 3, 0,
		// Right
		1, 5, 6,
		6, 2, 1,

		// Back
		5, 4, 7,
		7, 6, 5,

		// Left
		4, 0, 3,
		3, 7, 4,

		// Top
		3, 2, 6,
		6, 7, 3,

		// Bottom
		4, 5, 1,
		1, 0, 4
	};

	m->vertices = malloc(sizeof(vertex) * m->vertices_amount);
	m->indices = malloc(sizeof(unsigned int) * m->indices_amount);

	memcpy(m->vertices, vertices, sizeof(vertex) * m->vertices_amount);
	memcpy(m->indices, indices, sizeof(unsigned int) * m->indices_amount);	

	m->layout = create_vertex_layout();

	return m;
}

mesh create_line(vertex* vertices, unsigned int size)
{
	mesh m = malloc(sizeof(struct mesh));

	m->vertices = NULL;
	m->indices = NULL;

	m->vertices_amount = size;
	m->indices_amount = size;

	m->vertices = malloc(sizeof(vertex) * m->vertices_amount);
	m->indices = malloc(sizeof(vertex) * m->indices_amount);

	memcpy(m->vertices, vertices, size);

	for (unsigned int i = 0; i < size; i++)
	{
		m->indices[i] = i;
	}

	return m;
}

void load_mesh_data(mesh m)
{
	LOG_INFO("Loaded a mesh of %u vertices and %u indices", m->vertices_amount, m->indices_amount);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertex) * m->vertices_amount, m->vertices, GL_STATIC_DRAW);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(unsigned int) * m->indices_amount, m->indices, GL_STATIC_DRAW);
}

void draw_mesh(mesh m, unsigned int amount)
{
	if (m == NULL)
		return;

	glDrawElementsInstanced(
		GL_TRIANGLES,
		m->indices_amount,
		GL_UNSIGNED_INT,
		NULL,
		amount
	);
}

void draw_lines(mesh m, unsigned int amount)
{
	if (m == NULL)
		return;

	glDrawElementsInstanced(
		GL_LINE_LOOP,
		m->indices_amount,
		GL_UNSIGNED_INT,
		NULL,
		amount
	);
}

void destroy_mesh(mesh m)
{
	free(m->vertices);
	free(m->indices);
	free(m);
}

unsigned int get_mesh_indices_amount(mesh m)
{
	return m->indices_amount;
}

vertex_layout get_mesh_vertex_layout(mesh m)
{
	return m->layout;
}
