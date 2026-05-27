#include "mesh.h"
#include "vertex.h"
#include "vertex_layout.h"
#include "logger.h"
#include "debug.h"

#include "glad/glad.h"
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

#define CUBE_VERTICES_AMOUNT 8
#define CUBE_INDICES_AMOUNT 36

struct mesh
{
	void* vertices; // Peut contenir différent type de vertex
	size_t vertices_size;
	unsigned int vertices_amount;

	unsigned int* indices;
	unsigned int indices_amount;

	vertex_layout layout; // doit être corda avec les type de vertex dans le buffer
};

mesh create_cube()
{
	mesh m = malloc(sizeof(struct mesh));

	m->vertices = NULL;
	m->vertices_size = sizeof(vertex) * CUBE_VERTICES_AMOUNT;
	m->vertices_amount = CUBE_VERTICES_AMOUNT;

	m->indices = NULL;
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

	m->vertices = malloc(m->vertices_size);
	memcpy(m->vertices, vertices, m->vertices_size);

	m->indices = malloc(sizeof(unsigned int) * m->indices_amount);
	memcpy(m->indices, indices, sizeof(unsigned int) * m->indices_amount);	

	m->layout = create_vertex_layout();

	return m;
}

mesh create_line(vertex* vertices, unsigned int size)
{
	mesh m = malloc(sizeof(struct mesh));

	m->vertices = NULL;
	m->vertices_size = sizeof(vertex) * size;
	m->vertices_amount = size;

	m->indices = NULL;
	m->indices_amount = size;

	m->vertices = malloc(m->vertices_size);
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
	LOG_INFO("Loaded a mesh to GPU of %u vertices and %u indices", m->vertices_amount, m->indices_amount);

	GL_CALL(glBufferData(GL_ARRAY_BUFFER,
	             m->vertices_size,
	             m->vertices,
	             GL_STATIC_DRAW));

	GL_CALL(glBufferData(GL_ELEMENT_ARRAY_BUFFER,
	             sizeof(unsigned int) * m->indices_amount,
	             m->indices,
	             GL_STATIC_DRAW));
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
