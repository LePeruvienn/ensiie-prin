#ifndef RENDERER_H
#define RENDERER_H

#include "environment.h"
#include "camera.h"

void init_renderer();

void clear_screen();

void render(env e, camera c);

#endif // RENDERER_H
