#include "batcher.h"
#include "particule.h"
#include "source.h"
#include "shader.h"
#include "logger.h"
#include "geometry.h"
#include "vertex_layout.h"

#include "glad/glad.h"

#include <stddef.h>
#include <stdlib.h>
#include <math.h>

#define START_BATCH_INSTANCE_SIZE 500
#define REALLOC_BATCH_INSTANCE_FACTOR 2

struct batch_instance
{
	float x, y, z;         // position
	float sx, sy, sz;      // scale
	unsigned char r, g, b; // color
};

struct batcher
{
	geometry geo;
	shader program;
	GLuint instance_VBO;

	batch_instance* instances;
	size_t instances_amount;
	size_t instances_size;

	vertex_layout layout;
};

vertex_layout create_instance_layout()
{
	vertex_attr attributes[3];

	attributes[0].id = INSTANCE_ATTR_POSITION;
	attributes[0].size = 3;
	attributes[0].type = GL_FLOAT;
	attributes[0].normalized = GL_FALSE;
	attributes[0].offset = offsetof(batch_instance, x);
	attributes[0].divisor = 1;

	attributes[1].id = INSTANCE_ATTR_SCALE;
	attributes[1].size = 3;
	attributes[1].type = GL_FLOAT;
	attributes[1].normalized = GL_FALSE;
	attributes[1].offset = offsetof(batch_instance, sx);
	attributes[1].divisor = 1;

	attributes[2].id = INSTANCE_ATTR_COLOR;
	attributes[2].size = 3;
	attributes[2].type = GL_UNSIGNED_BYTE;
	attributes[2].normalized = GL_TRUE;
	attributes[2].offset = offsetof(batch_instance, r);
	attributes[2].divisor = 1;

	return create_custom_layout(attributes, 3, sizeof(batch_instance));
}

batcher create_batcher(geometry g, shader program)
{
	batcher b = malloc(sizeof(struct batcher));

	b->geo = g;
	b->program = program;
	b->layout = create_instance_layout();

	b->instances_amount = 0;
	b->instances_size = START_BATCH_INSTANCE_SIZE;
	b->instances = malloc(b->instances_size * sizeof(batch_instance));

	if (b->instances == NULL)
	{
		LOG_ERROR("Failed to allocate batcher instances buffer.");
		return NULL;
	}
	
	bind_geometry(b->geo);

	glGenBuffers(1, &b->instance_VBO);
	glBindBuffer(GL_ARRAY_BUFFER, b->instance_VBO);
	setup_vao_attributes(b->layout);

	glBindBuffer(GL_ARRAY_BUFFER, 0);

	unbind_geometry(b->geo);

	return b;
}

void free_batcher(batcher b)
{
	if (b == NULL)
	{
		LOG_ERROR("Tried to free a NULL batcher ptr");
		return;
	}

	glDeleteBuffers(1, &b->instance_VBO);

	free_vertex_layout(b->layout);
	free(b->instances);
	free(b);
}


batch_instance* get_next_batch_slot(batcher b)
{
	if (b->instances_amount >= b->instances_size)
	{
		b->instances_size = b->instances_size * REALLOC_BATCH_INSTANCE_FACTOR;

		batch_instance* instances = realloc(b->instances, b->instances_size * sizeof(batch_instance));

		if (instances == NULL)
		{
			LOG_ERROR("Realloc of batcher instance buffer failed.");
			return NULL;
		}

		b->instances = instances;
	}
	
	// Attention ! Si le slot n'est pas utiliser alors il sera perdu !!
	return &b->instances[b->instances_amount++];
}

void begin_batch(batcher b)
{
	b->instances_amount = 0;
}

void batch_particule(batcher b, particule p)
{
	batch_instance* slot = get_next_batch_slot(b);

	if (slot == NULL)
	{
		return;
	}

	slot->x = get_x(p);
	slot->y = get_y(p);
	slot->z = get_z(p);

	slot->sx = 1.0f;
	slot->sy = 1.0f;
	slot->sz = 1.0f;

	slot->r = 255;
	slot->g = floor(255.0 / get_masse(p));
	slot->b = 0;
}

void batch_source(batcher b, source s)
{
	batch_instance* slot = get_next_batch_slot(b);

	if (slot == NULL)
	{
		return;
	}

	slot->x = get_source_x(s);
	slot->y = get_source_y(s);
	slot->z = get_source_z(s);

	slot->sx = 2.f;
	slot->sy = 2.f;
	slot->sz = 2.f;

	slot->r = 0;
	slot->g = 0;
	slot->b = 255;
}

void batch_bind(batcher b)
{
	bind_shader(b->program);
	bind_geometry(b->geo);
	glBindBuffer(GL_ARRAY_BUFFER, b->instance_VBO);
}

void batch_draw(batcher b)
{
	glBufferData(
		GL_ARRAY_BUFFER,
		b->instances_amount * sizeof(batch_instance),
		b->instances,
		GL_DYNAMIC_DRAW
	);

	draw_geometry_instanced(b->geo, GL_TRIANGLES, b->instances_amount);
}

void batch_unbind(batcher b)
{
	unbind_shader();
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	unbind_geometry(b->geo);
}

void flush_batch(batcher b)
{
	batch_bind(b);
	batch_draw(b);
	batch_unbind(b);
}

shader get_batcher_shader(batcher b)
{
	return b->program;
}
