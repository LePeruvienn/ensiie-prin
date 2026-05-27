#ifndef VERTEX_H
#define VERTEX_H

#include "glad/glad.h"

#include <stddef.h>

// Disposition des attributs des layouts
#define VERTEX_ATTR_POSITION   0
#define VERTEX_ATTR_COLOR      1
#define INSTANCE_ATTR_POSITION 2
#define INSTANCE_ATTR_SCALE    3
#define INSTANCE_ATTR_COLOR    4

#define MAX_VERTEX_ATTRIBUTE_AMOUNT 5

typedef struct vertex vertex;
typedef struct vertex_attr vertex_attr;
typedef struct vertex_layout* vertex_layout;

struct vertex
{
	float x, y, z;
	unsigned char r, g, b, a;
};

struct vertex_attr
{
	GLuint id;
	GLint size;
	GLenum type;
	GLboolean normalized;
	size_t offset;

	GLuint divisor;
};

vertex_layout create_custom_layout(vertex_attr* attributes,
                                   unsigned int attribute_amount,
                                   GLsizei stride);

vertex_layout create_vertex_layout();
vertex_layout create_instance_layout();

void free_vertex_layout(vertex_layout layout);

void setup_vao_attributes(vertex_layout layout);

#endif // VERTEX_H
