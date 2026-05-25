#include "geometry.h"
#include "logger.h"
#include "debug.h"
#include "mesh.h"
#include "shader.h"

#include "glad/glad.h"
#include <stdlib.h>
#include <stddef.h>

struct geometry
{
	GLuint VAO;
	GLuint VBO;
	GLuint EBO;

	GLenum type;
	unsigned int indices_amount;
};

geometry create_geometry(mesh m)
{
	geometry g = malloc(sizeof(struct geometry));

	g->indices_amount = get_mesh_indices_amount(m);

	glGenVertexArrays(1, &g->VAO);
	glGenBuffers(1, &g->VBO);
	glGenBuffers(1, &g->EBO);

	glBindVertexArray(g->VAO);
	glBindBuffer(GL_ARRAY_BUFFER, g->VBO);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, g->EBO);

	GL_CALL(glVertexAttribPointer(
		VERTEX_ATTR_POSITION,
		3,
		GL_FLOAT,
		GL_FALSE,
		sizeof(vertex),
		(void*) offsetof(vertex, x)
	));
	glEnableVertexAttribArray(VERTEX_ATTR_POSITION);

	GL_CALL(glVertexAttribPointer(
		VERTEX_ATTR_COLOR,
		4,
		GL_UNSIGNED_BYTE,
		GL_TRUE,
		sizeof(vertex),
		(void*) offsetof(vertex, r)
	));

	glEnableVertexAttribArray(VERTEX_ATTR_COLOR);

	load_mesh_data(m);

	glBindVertexArray(0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

	return g;
}

geometry create_cube_geometry()
{
	mesh m = create_cube();
	geometry g = create_geometry(m);

	destroy_mesh(m);

	return g;
}

void free_geometry(geometry g)
{
	free(g);
}

void bind_geometry(geometry g)
{
	if (g == NULL)
	{
		LOG_ERROR("Trying to bind a null geometry");
	}

	glBindVertexArray(g->VAO);
	glBindBuffer(GL_ARRAY_BUFFER, g->VBO);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, g->EBO);
}

void unbind_geometry(geometry g)
{
	if (g == NULL)
	{
		LOG_ERROR("Trying to unbind a null geometry");
	}

	glBindVertexArray(0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}

void draw_geometry(geometry g, GLenum mode)
{
	if (g == NULL)
	{
		LOG_ERROR("Cannot draw a NULL geometry.");
		return;
	}

	glDrawElements(
		mode,
		g->indices_amount,
		GL_UNSIGNED_INT,
		NULL
	);
}

void draw_geometry_instanced(geometry g, GLenum mode, unsigned int amount)
{
	if (g == NULL)
	{
		LOG_ERROR("Cannot draw a NULL geometry.");
		return;
	}

	glDrawElementsInstanced(
		mode,
		g->indices_amount,
		GL_UNSIGNED_INT,
		NULL,
		amount
	);
}
