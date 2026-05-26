#include "batcher.h"
#include "particule.h"
#include "source.h"
#include "shader.h"
#include "debug.h"
#include "logger.h"
#include "geometry.h"


#include "glad/glad.h"

#include <stddef.h>
#include <stdlib.h>
#include <math.h>

#define MAX_BATCH_INSTANCE_AMOUNT 1000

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

	batch_instance instances[MAX_BATCH_INSTANCE_AMOUNT];
	size_t instances_amount;
};

batcher create_batcher(geometry g, shader program)
{
	batcher b = malloc(sizeof(struct batcher));

	b->geo = g;
	b->program = program;
	b->instances_amount = 0;

	bind_geometry(b->geo);

	glGenBuffers(1, &b->instance_VBO);

	glBindBuffer(GL_ARRAY_BUFFER, b->instance_VBO);
	GL_CALL(glVertexAttribPointer(
		INSTANCE_ATTR_POSITION,
		3,
		GL_FLOAT,
		GL_FALSE,
		sizeof(batch_instance),
		(void*) offsetof(batch_instance, x)
	));

	GL_CALL(glVertexAttribPointer(
		INSTANCE_ATTR_SCALE,
		3,
		GL_FLOAT,
		GL_FALSE,
		sizeof(batch_instance),
		(void*) offsetof(batch_instance, sx)
	));

	GL_CALL(glVertexAttribPointer(
		INSTANCE_ATTR_COLOR,
		3,
		GL_UNSIGNED_BYTE,
		GL_TRUE,
		sizeof(batch_instance),
		(void*) offsetof(batch_instance, r)
	));

	glEnableVertexAttribArray(INSTANCE_ATTR_POSITION);
	glEnableVertexAttribArray(INSTANCE_ATTR_SCALE);
	glEnableVertexAttribArray(INSTANCE_ATTR_COLOR);

	glVertexAttribDivisor(INSTANCE_ATTR_POSITION, 1);
	glVertexAttribDivisor(INSTANCE_ATTR_SCALE, 1);
	glVertexAttribDivisor(INSTANCE_ATTR_COLOR, 1);

	glBindBuffer(GL_ARRAY_BUFFER, 0);

	unbind_geometry(b->geo);

	return b;
}

batch_instance* get_next_batch_slot(batcher b)
{
	if (b->instances_amount >= MAX_BATCH_INSTANCE_AMOUNT)
	{
		LOG_ERROR("Batcher instances buffer is full !");
		return NULL;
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

	slot->sx = 0.5;
	slot->sy = 0.5;
	slot->sz = 0.5;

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
