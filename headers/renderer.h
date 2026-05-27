#ifndef RENDERER_H
#define RENDERER_H

#include "environment.h"
#include "camera.h"

void init_renderer();

void clear_screen();

void render(env e, camera c, unsigned int w, unsigned int h);

#endif // RENDERER_H
