#ifndef BATCHER_H
#define BATCHER_H

#include "geometry.h"
#include "particule.h"
#include "source.h"
#include "shader.h"

#include "glad/glad.h"

typedef struct batcher* batcher;
typedef struct batch_instance batch_instance;

batcher create_batcher(geometry g, shader program);
void free_batcher(batcher b);

void begin_batch(batcher b);

void batch_particule(batcher b, particule p);
void batch_source(batcher b, source s);

void batch_bind(batcher b);
void batch_draw(batcher b);
void batch_unbind(batcher b);

void flush_batch(batcher b);

shader get_batcher_shader(batcher b);

#endif // BATCHER_H
