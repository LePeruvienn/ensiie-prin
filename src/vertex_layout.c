#include "vertex_layout.h"
#include "vertex.h"
#include "debug.h"

#include "glad/glad.h"

#include <stdlib.h>
#include <stddef.h>

struct vertex_layout
{
	GLsizei stride;
	vertex_attr attributes[MAX_VERTEX_ATTRIBUTE_AMOUNT];
	unsigned int attribute_amount;
};

vertex_layout create_custom_layout(vertex_attr* attributes,
                                   unsigned int attribute_amount,
                                   GLsizei stride)
{
	if (attribute_amount > MAX_VERTEX_ATTRIBUTE_AMOUNT)
	{
		LOG_ERROR("To many vertex layout attributes for custom layout.");
		return NULL;
	}

	vertex_layout layout = malloc(sizeof(struct vertex_layout));

	layout->attribute_amount = attribute_amount;
	layout->stride = stride;

	for (unsigned int i = 0; i < attribute_amount; ++i)
	{
		layout->attributes[i] = attributes[i];
	}

	return layout;
}

vertex_layout create_vertex_layout()
{
	vertex_layout layout = malloc(sizeof(struct vertex_layout));

	layout->stride = sizeof(vertex);
	layout->attribute_amount = 2;

	vertex_attr* attr = layout->attributes;

	attr[0].id = VERTEX_ATTR_POSITION;
	attr[0].size = 3;
	attr[0].type = GL_FLOAT;
	attr[0].normalized = GL_FALSE;
	attr[0].offset = offsetof(vertex, x);
	attr[0].divisor = 0;

	attr[1].id = VERTEX_ATTR_COLOR;
	attr[1].size = 3;
	attr[1].type = GL_UNSIGNED_BYTE;
	attr[1].normalized = GL_TRUE;
	attr[1].offset = offsetof(vertex, r);
	attr[1].divisor = 0;

	return layout;
}

vertex_layout create_vertex_nc_layout()
{
	vertex_layout layout = malloc(sizeof(struct vertex_layout));

	layout->stride = sizeof(vertex_nc);
	layout->attribute_amount = 3;

	vertex_attr* attr = layout->attributes;

	attr[0].id = VERTEX_ATTR_POSITION;
	attr[0].size = 3;
	attr[0].type = GL_FLOAT;
	attr[0].normalized = GL_FALSE;
	attr[0].offset = offsetof(vertex_nc, x);
	attr[0].divisor = 0;

	attr[1].id = VERTEX_ATTR_COLOR;
	attr[1].size = 3;
	attr[1].type = GL_UNSIGNED_BYTE;
	attr[1].normalized = GL_TRUE;
	attr[1].offset = offsetof(vertex_nc, r);
	attr[1].divisor = 0;

	attr[2].id = VERTEX_ATTR_NORMAL;
	attr[2].size = 3;
	attr[2].type = GL_FLOAT;
	attr[2].normalized = GL_FALSE;
	attr[2].offset = offsetof(vertex_nc, nx);
	attr[2].divisor = 0;

	return layout;
}

void free_vertex_layout(vertex_layout layout)
{
	free(layout);
}

void setup_vao_attributes(vertex_layout layout)
{
	for (unsigned int i = 0; i < layout->attribute_amount; ++i)
	{
		vertex_attr* attr = &layout->attributes[i];

		GL_CALL(glVertexAttribPointer(
			attr->id,
			attr->size,
			attr->type,
			attr->normalized,
			layout->stride,
			(void*) attr->offset
		));
		
		glEnableVertexAttribArray(attr->id);

		if (attr->divisor != 0)
		{
			glVertexAttribDivisor(attr->id, attr->divisor);
		}
	}
}
